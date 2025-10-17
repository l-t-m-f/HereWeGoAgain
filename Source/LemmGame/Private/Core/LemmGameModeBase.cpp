#include "Core/LemmGameModeBase.h"

#include "Core/LemmGameStateBase.h"
#include "Core/LemmNonePawn.h"
#include "Player/LemmPlayerController.h"
#include "Player/LemmPlayerState.h"
#include "UI/LemmHUD.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmGameModeBase)

ALemmGameModeBase::ALemmGameModeBase()
{
	GameStateClass = ALemmGameStateBase::StaticClass();
	PlayerControllerClass = ALemmPlayerController::StaticClass();
	DefaultPawnClass = ALemmNonePawn::StaticClass();
	PlayerStateClass = ALemmPlayerState::StaticClass();
	HUDClass = ALemmHUD::StaticClass();
}