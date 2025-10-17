#include "Player/LemmPlayerController.h"

#include "Player/Camera/LemmPlayerCameraManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmPlayerController)

ALemmPlayerController::ALemmPlayerController()
{
	PlayerCameraManagerClass = ALemmPlayerCameraManager::StaticClass();
	
	// SetShowMouseCursor(true);
	// bEnableClickEvents = true;
}