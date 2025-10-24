#pragma once

#include "GameFramework/GameModeBase.h"

#include "LemmGameModeBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFakeGameSecond);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDollSpawned, int32, Remains);

UCLASS()
class ALemmGameModeBase : public AGameModeBase
{
	
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable, Category="Events", meta=(AllowPrivateAccess = true))
	FOnFakeGameSecond OnFakeGameSecond;
public:
	ALemmGameModeBase();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDollSpawned OnDollSpawned;
	

	virtual void BeginPlay() override;

	void FakeGameSecond();
	
};
