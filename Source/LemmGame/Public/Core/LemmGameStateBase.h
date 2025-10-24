#pragma once

#include "GameFramework/GameStateBase.h"

#include "LemmGameStateBase.generated.h"

class ULemmVictoryComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDollCollected, int32, Tally);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDollLost, int32, Tally);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPointsChanged, int32, Points);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardPickedUp, int32, ID);

UCLASS()
class ALemmGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnDollCollected OnDollCollected;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnDollLost OnDollLost;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnPointsChanged OnPointsChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnCardPickedUp OnCardPickedUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<ULemmVictoryComponent> VictoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	int32 Points;
	
public:
	ALemmGameStateBase();

	void CollectDoll();
	void LoseDoll();
	void PickUpCard(int32 SpellID);

	static FName VictoryName;
};
