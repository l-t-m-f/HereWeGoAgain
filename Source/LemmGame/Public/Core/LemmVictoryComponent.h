#pragma once

#include "LemmVictoryComponent.generated.h"

UCLASS()
class ULemmVictoryComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 CollectedDollCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 LostDollCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 NeededToWin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 TotalDolls;

public:
	ULemmVictoryComponent();
	
	void			  IncrementCollectedDollCount();
	void			  IncrementLostDollCount();

	FORCEINLINE int32 GetCollectedDollCount() const { return CollectedDollCount; }
	FORCEINLINE int32 GetLostDollCount() const { return LostDollCount; }
	FORCEINLINE int32 GetTotalDolls() const { return TotalDolls; }
};
