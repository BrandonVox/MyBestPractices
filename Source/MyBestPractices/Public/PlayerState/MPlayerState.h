// Copyright Brandon Vox.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MPlayerState.generated.h"

class UMAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class MYBESTPRACTICES_API AMPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AMPlayerState();

private: // Property
	UPROPERTY()
	TObjectPtr<UMAbilitySystemComponent> ASC_My;
};
