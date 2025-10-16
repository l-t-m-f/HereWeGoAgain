#include "LemmGameModeBase.h"

#include "LemmGameStateBase.h"
#include "LemmHUD.h"
#include "LemmNonePawn.h"
#include "LemmPlayerController.h"
#include "LemmPlayerState.h"

ALemmGameModeBase::ALemmGameModeBase()
{
	GameStateClass = ALemmGameStateBase::StaticClass();
	PlayerControllerClass = ALemmPlayerController::StaticClass();
	DefaultPawnClass = ALemmNonePawn::StaticClass();
	PlayerStateClass = ALemmPlayerState::StaticClass();
	HUDClass = ALemmHUD::StaticClass();
}