#pragma once

#include "LemmVictoryComponent.generated.h"

UCLASS()
class ULemmVictoryComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 CollectedDolls;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 LossDolls;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 NeededToWin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32 TotalDolls;

public:
	ULemmVictoryComponent();

	void			  CollectDoll();

	FORCEINLINE int32 GetTotalDolls() const { return TotalDolls; }
};
