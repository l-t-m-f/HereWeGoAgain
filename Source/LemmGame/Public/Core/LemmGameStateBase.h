#pragma once

#include "GameFramework/GameStateBase.h"

#include "LemmGameStateBase.generated.h"

class ULemmVictoryComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDollCollected, int32, Tally);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDollLost, int32, Tally);

UCLASS()
class ALemmGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnDollCollected OnDollCollected;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnDollLost OnDollLost;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<ULemmVictoryComponent> VictoryComponent;
	
public:
	ALemmGameStateBase();

	void CollectDoll();
	void LoseDoll();

	static FName VictoryName;
};
