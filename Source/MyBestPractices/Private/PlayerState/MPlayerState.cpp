// Copyright Brandon Vox.


#include "PlayerState/MPlayerState.h"

#include "Component/MAbilitySystemComponent.h"

AMPlayerState::AMPlayerState()
{
	
	bReplicates = true;
	SetNetUpdateFrequency(100.f);
	
	
	ASC_My = CreateDefaultSubobject<UMAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	ASC_My->SetIsReplicated(true);
	ASC_My->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
}

UAbilitySystemComponent* AMPlayerState::GetAbilitySystemComponent() const
{
	return ASC_My;
}
