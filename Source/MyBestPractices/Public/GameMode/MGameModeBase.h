// Copyright Brandon Vox.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class MYBESTPRACTICES_API AMGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
};
