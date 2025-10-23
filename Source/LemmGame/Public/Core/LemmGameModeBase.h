#pragma once

#include "GameFramework/GameModeBase.h"

#include "LemmGameModeBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFakeGameSecond);

UCLASS()
class ALemmGameModeBase : public AGameModeBase
{
	
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable, Category="Events", meta=(AllowPrivateAccess = true))
	FOnFakeGameSecond OnFakeGameSecond;
	
public:
	ALemmGameModeBase();

	virtual void BeginPlay() override;

	void FakeGameSecond();
	
};
