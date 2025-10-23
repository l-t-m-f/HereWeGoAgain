#include "Core/LemmGameModeBase.h"

#include "Core/LemmGameStateBase.h"
#include "Player/LemmPlayerAvatar.h"
#include "Player/LemmPlayerController.h"
#include "Player/LemmPlayerState.h"
#include "UI/LemmHUD.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmGameModeBase)

ALemmGameModeBase::ALemmGameModeBase()
{
	GameStateClass = ALemmGameStateBase::StaticClass();
	PlayerControllerClass = ALemmPlayerController::StaticClass();
	DefaultPawnClass = ALemmPlayerAvatar::StaticClass();
	PlayerStateClass = ALemmPlayerState::StaticClass();
	HUDClass = ALemmHUD::StaticClass();
}

void ALemmGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	FTimerHandle   Handle = FTimerHandle();
	TimerManager.SetTimer(Handle, FTimerDelegate().CreateUObject(this, &ALemmGameModeBase::FakeGameSecond), 0.9746f, true);
}

void ALemmGameModeBase::FakeGameSecond()
{
	OnFakeGameSecond.Broadcast();
}