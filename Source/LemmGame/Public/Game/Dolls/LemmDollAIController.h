#pragma once

#include "AIController.h"
#include "LemmDollBehaviorRoam.h"

#include "LemmDollAIController.generated.h"

class ULemmDollBehaviorBase;

UCLASS()
class ALemmDollAIController : public AAIController
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess))
	TObjectPtr<ULemmDollBehaviorBase> CurrentBehavior;

public:
	ALemmDollAIController();

	void			   SetCurrentBehavior(TSubclassOf<ULemmDollBehaviorBase> BehaviorClass);

	static FORCEINLINE TSubclassOf<ULemmDollBehaviorBase> GetDefaultDollBehavior() { return ULemmDollBehaviorRoam::StaticClass(); }
	FORCEINLINE ULemmDollBehaviorBase*					  GetCurrentBehavior() const { return CurrentBehavior; }
};
