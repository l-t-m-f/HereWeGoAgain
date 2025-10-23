#pragma once
#include "GameFramework/HUD.h"

#include "LemmHUD.generated.h"

UCLASS()
class ALemmHUD : public AHUD
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	TSubclassOf<UUserWidget> GameHUDLayoutClass;
	
public:
	ALemmHUD();

	virtual void BeginPlay() override;
	
};
