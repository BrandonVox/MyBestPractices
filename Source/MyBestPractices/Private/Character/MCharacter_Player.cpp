// Copyright Brandon Vox.


#include "Character/MCharacter_Player.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Component/MComponent_Attack.h"

AMCharacter_Player::AMCharacter_Player()
{
}

void AMCharacter_Player::PawnClientRestart()
{
	Super::PawnClientRestart();
	SetupInputMappingContext();
}

void AMCharacter_Player::SetupInputMappingContext()
{
	// Add IMC -> Enhanced Input Subsystem
	// Only player can control the character
	// Local Player
	// Player Controller

	// This Character is possessed by Player Controller
	// Apqawn

	APlayerController* MyPlayerController = GetController<APlayerController>();
	check(MyPlayerController);

	ULocalPlayer* MyLocalPlayer = MyPlayerController->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(MyLocalPlayer);

	check(EnhancedInputSubsystem);

	if (!EnhancedInputSubsystem->HasMappingContext(IMC_BasicMovement))
	{
		EnhancedInputSubsystem->AddMappingContext(IMC_BasicMovement, 0);
	}

	if (!EnhancedInputSubsystem->HasMappingContext(IMC_Combat))
	{
		EnhancedInputSubsystem->AddMappingContext(IMC_Combat, 0);
	}
}

void AMCharacter_Player::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInputComponent->BindAction
	(
		IA_Jump,
		ETriggerEvent::Triggered,
		this,
		&AMCharacter_Player::HandleIA_Jump_Triggered
	);

	EnhancedInputComponent->BindAction
	(
		IA_Look,
		ETriggerEvent::Triggered,
		this,
		&AMCharacter_Player::HandleIA_Look_Triggered
	);

	EnhancedInputComponent->BindAction
	(
		IA_Move,
		ETriggerEvent::Triggered,
		this,
		&AMCharacter_Player::HandleIA_Move_Triggered
	);

	EnhancedInputComponent->BindAction
	(
		IA_Attack,
		ETriggerEvent::Triggered,
		this,
		&AMCharacter_Player::HandleIA_Attack_Triggered
	);
}

void AMCharacter_Player::HandleIA_Jump_Triggered()
{
	// UE_LOG(LogTemp, Warning, TEXT("HandleIA_Jump_Triggered"));
	Jump();
}

void AMCharacter_Player::HandleIA_Look_Triggered(const FInputActionValue& InputActionValue)
{
	// X Y
	FVector2D AxisValue = InputActionValue.Get<FVector2D>();

	// UE_LOG(LogTemp, Warning, TEXT("Look X = %f, Y = %f"), AxisValue.X, AxisValue.Y);
	AddControllerYawInput(AxisValue.X); // looking left right Axis.X
	AddControllerPitchInput(AxisValue.Y); // looking up down Axis.y
}

void AMCharacter_Player::HandleIA_Move_Triggered(const FInputActionValue& InputActionValue)
{
	FVector2D AxisValue = InputActionValue.Get<FVector2D>().GetClampedToMaxSize(1.f);
	if (ShouldNormalizeMovementInput())
	{
		AxisValue.Normalize();
	}

	// UE_LOG(LogTemp, Warning, TEXT("Moment Input Length = %f"), AxisValue.Length());

	FRotator Rotation_Controller = FRotator(0.0, GetControlRotation().Yaw, 0.0);
	FRotationMatrix RotationMatrix_Movement = FRotationMatrix(Rotation_Controller);

	FVector Movement_Direction_Forward = RotationMatrix_Movement.GetUnitAxis(EAxis::X);
	FVector Movement_Direction_Right = RotationMatrix_Movement.GetUnitAxis(EAxis::Y);

	AddMovementInput(Movement_Direction_Forward, AxisValue.Y);
	AddMovementInput(Movement_Direction_Right, AxisValue.X);
}

bool AMCharacter_Player::ShouldNormalizeMovementInput_Implementation() const
{
	return true;
}

void AMCharacter_Player::HandleIA_Attack_Triggered(const FInputActionValue& InputActionValue)
{
	// Component_Attack -> LocalInputPressed
	if (Component_Attack != nullptr)
	{
		Component_Attack->LocalInputPressed();
	}
}
