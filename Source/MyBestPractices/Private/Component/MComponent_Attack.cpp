// Copyright Brandon Vox.


#include "Component/MComponent_Attack.h"

#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

DEFINE_LOG_CATEGORY_STATIC(LogInputAttack, Log, All);
DEFINE_LOG_CATEGORY_STATIC(LogPlayMontageAttack, Log, All);

// Sets default values for this component's properties
UMComponent_Attack::UMComponent_Attack()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	// ...
}

void UMComponent_Attack::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UMComponent_Attack, bIsAttacking, COND_None, REPNOTIFY_OnChanged);
}

// Called when the game starts
void UMComponent_Attack::BeginPlay()
{
	Super::BeginPlay();

	UAnimInstance* AnimInstance_Owner = GetAnimInstanceFromOwner();

	AnimInstance_Owner
		->OnMontageBlendingOut.AddDynamic(this, &UMComponent_Attack::HandleAnyMontageBlendingOut);

	AnimInstance_Owner
		->OnMontageSectionChanged.AddDynamic(this, &UMComponent_Attack::HandleAnyMontageSectionChanged);
}


// Called every frame
// void UMComponent_Attack::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
// {
// 	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
//
// 	// ...
// }

void UMComponent_Attack::LocalInputPressed()
{
#if ENABLE_VISUAL_LOG
	if (FVisualLogger::Get().IsRecording())
	{
		UE_VLOG(GetOwner(), LogInputAttack, Warning, TEXT("LocalInputPressed"));
	}
#endif

	Server_TryAttack();

	// autonomous proxy
	if (bIsAttacking)
	{
		if (Name_Section_Next != NAME_None)
		{
			// is attacking & in combo window
			// if AP -> chain combo 
			if (GetOwnerRole() == ROLE_AutonomousProxy)
			{
				SetupNextSection(Name_Section_Next);
				Name_Section_Next = NAME_None;
			}
		}
	}
}

void UMComponent_Attack::TryAttack()
{
	if (!bIsAttacking)
	{
		Set_bIsAttacking(true);
	}
}

void UMComponent_Attack::Server_TryAttack_Implementation()
{
	// Server
	if (!bIsAttacking) // is not attacking
	{
		Set_bIsAttacking(true);
	}
	else // is attacking, check if combo window is open to set next section
	{
		if (Name_Section_Next != NAME_None)
		{
			SetupNextSection(Name_Section_Next);
			// UE_LOG(LogTemp, Warning, TEXT("Consume Combo Input"));
			Name_Section_Next = NAME_None;
		}
	}
}

void UMComponent_Attack::PlayMontage_Attack()
{
#if ENABLE_VISUAL_LOG
	if (FVisualLogger::Get().IsRecording())
	{
		UE_VLOG(GetOwner(), LogPlayMontageAttack, Display, TEXT("PlayMontage_Attack"));
	}
#endif
	
	GetAnimInstanceFromOwner()->Montage_Play(Montage_Attack);
}

void UMComponent_Attack::HandleComboWindow_Open(FName InName_Section_Next)
{
	// UE_LOG(LogTemp, Warning, TEXT("HandleComboWindow_Open"));
	Component_Audio_ComboWindow = UGameplayStatics::SpawnSound2D(this, Sound_ComboWindow);

	Name_Section_Next = InName_Section_Next;
}

void UMComponent_Attack::HandleComboWindow_Close()
{
	// UE_LOG(LogTemp, Warning, TEXT("HandleComboWindow_Close"));
	if (Component_Audio_ComboWindow != nullptr)
	{
		Component_Audio_ComboWindow->Stop();
	}

	Name_Section_Next = NAME_None;
}

void UMComponent_Attack::SetupNextSection(FName InNextSectionName)
{
	UAnimInstance* AnimInstance_Owner = GetAnimInstanceFromOwner();
	FName Name_Section_Current = AnimInstance_Owner->Montage_GetCurrentSection(Montage_Attack);

	AnimInstance_Owner
		->Montage_SetNextSection(Name_Section_Current, InNextSectionName, Montage_Attack);
}

void UMComponent_Attack::ResetAttack()
{
	Name_Section_Next = NAME_None;
	Set_bIsAttacking(false);
}

void UMComponent_Attack::Set_bIsAttacking(bool bNewValue)
{
	if (GetOwnerRole() == ROLE_Authority)
	{
		bIsAttacking = bNewValue;
		OnSet_bIsAttacking();
	}
}

void UMComponent_Attack::OnSet_bIsAttacking()
{
	if (bIsAttacking)
	{
		PlayMontage_Attack();
	}
	else
	{
		// // UE_LOG(LogTemp, Warning, TEXT("bIsAttacking = false"));
	}
}

void UMComponent_Attack::OnRep_bIsAttacking(bool bOldValue)
{
	OnSet_bIsAttacking();
	// client
	if (bIsAttacking == false)
	{
		UAnimInstance* AnimInstance_Owner = GetAnimInstanceFromOwner();
		if (AnimInstance_Owner->Montage_IsActive(Montage_Attack))
		{
			AnimInstance_Owner->Montage_Stop(Montage_Attack->GetDefaultBlendOutTime(), Montage_Attack);
		}
	}
}

void UMComponent_Attack::HandleAnyMontageBlendingOut(UAnimMontage* InMontage, bool bInterrupted)
{
	if (InMontage != Montage_Attack)
	{
		return;
	}

	// UE_LOG(LogTemp, Warning, TEXT("Handle Attacking Montage Blending Out"));


	ResetAttack();
}

void UMComponent_Attack::HandleAnyMontageSectionChanged(UAnimMontage* InMontage, FName InSectionName, bool bLooped)
{
	if (InMontage != Montage_Attack)
	{
		return;
	}

	// UE_LOG(LogTemp, Warning, TEXT("Handle Attacking Montage Section Changed: %s"), *InSectionName.ToString());

	// Client Jump to new section
	if (GetOwnerRole() == ROLE_Authority)
	{
		NetMulticast_ClientsOnly_RequestJumpToSection(InSectionName);
	}
}

void UMComponent_Attack::NetMulticast_ClientsOnly_RequestJumpToSection_Implementation(FName SectionNameToJump)
{
	if (GetOwnerRole() == ROLE_Authority)
	{
		return;
	}

	UAnimInstance* AnimInstance_Owner = GetAnimInstanceFromOwner();
	if (AnimInstance_Owner->Montage_GetCurrentSection(Montage_Attack) == SectionNameToJump)
	{
		return;
	}

	AnimInstance_Owner->Montage_JumpToSection(SectionNameToJump, Montage_Attack);
}

UAnimInstance* UMComponent_Attack::GetAnimInstanceFromOwner() const
{
	USkeletalMeshComponent* Mesh_Visual = GetOwner()->FindComponentByTag<USkeletalMeshComponent>(
		Tag_Component_Mesh_Visual);
	if (Mesh_Visual == nullptr)
	{
		return nullptr;
	}

	return Mesh_Visual->GetAnimInstance();
}
