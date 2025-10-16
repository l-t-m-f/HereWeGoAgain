#include "LemmPlayerController.h"

#include "LemmPlayerCameraManager.h"

ALemmPlayerController::ALemmPlayerController()
{
	PlayerCameraManagerClass = ALemmPlayerCameraManager::StaticClass();
}