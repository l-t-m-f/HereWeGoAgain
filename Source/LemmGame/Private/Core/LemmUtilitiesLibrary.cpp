#include "Core/LemmUtilitiesLibrary.h"

#include "Core/LemmGameModeBase.h"
#include "Core/LemmGameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/LemmPlayerAvatar.h"
#include "Player/LemmPlayerController.h"
#include "Player/LemmPlayerState.h"
#include "UI/LemmHUD.h"

ULemmUtilitiesLibrary::ULemmUtilitiesLibrary() {}

ALemmGameStateBase* ULemmUtilitiesLibrary::GetProjectGameState(const UObject* WorldContextObject)
{
	return Cast<ALemmGameStateBase>(UGameplayStatics::GetGameState(WorldContextObject));
}

ALemmGameModeBase* ULemmUtilitiesLibrary::GetProjectGameMode(const UObject* WorldContextObject)
{
	return Cast<ALemmGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
}

ALemmPlayerController* ULemmUtilitiesLibrary::GetProjectPlayerController(const UObject* WorldContextObject)
{
	return Cast<ALemmPlayerController>(UGameplayStatics::GetPlayerController(WorldContextObject, 0));
}

ALemmPlayerAvatar* ULemmUtilitiesLibrary::GetProjectPlayerCharacter(const UObject* WorldContextObject)
{
	return Cast<ALemmPlayerAvatar>(UGameplayStatics::GetPlayerCharacter(WorldContextObject, 0));
}

ALemmPlayerState* ULemmUtilitiesLibrary::GetProjectPlayerState(const UObject* WorldContextObject)
{
	return Cast<ALemmPlayerState>(UGameplayStatics::GetPlayerState(WorldContextObject, 0));
}

ALemmHUD* ULemmUtilitiesLibrary::GetProjectHUD(const UObject* WorldContextObject)
{
	return Cast<ALemmHUD>(UGameplayStatics::GetPlayerController(WorldContextObject, 0)->GetHUD());
}