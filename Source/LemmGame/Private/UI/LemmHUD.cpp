#include "UI/LemmHUD.h"

#include "Blueprint/UserWidget.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmHUD)

ALemmHUD::ALemmHUD()
{
	GameHUDLayoutClass = nullptr;	
}

void ALemmHUD::BeginPlay()
{
	Super::BeginPlay();

	UUserWidget *GameHUDLayout = CreateWidget<UUserWidget>(GetWorld(), GameHUDLayoutClass);
	GameHUDLayout->AddToViewport(0);
	
}