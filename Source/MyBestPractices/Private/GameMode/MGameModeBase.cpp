// Copyright Brandon Vox.


#include "GameMode/MGameModeBase.h"

void AMGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
#if ENABLE_VISUAL_LOG
	FVisualLogger::Get().SetIsRecording(true);
#endif
	
}

void AMGameModeBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
#if ENABLE_VISUAL_LOG
	FVisualLogger::Get().SetIsRecording(false);
#endif
}
