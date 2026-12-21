// Copyright Brandon Vox.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "MPlayerState.generated.h"

class UMAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class MYBESTPRACTICES_API AMPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public: // Function
	AMPlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

private: // Property
	UPROPERTY()
	TObjectPtr<UMAbilitySystemComponent> ASC_My;
};
