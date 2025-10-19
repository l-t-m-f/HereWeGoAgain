#pragma once

#include "AIController.h"

#include "LemmDollAIController.generated.h"

class ULemmDollActionBase;

UCLASS()
class ALemmDollAIController : public AAIController
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	FVector Destination;

	UPROPERTY(VisibleAnywhere)
	FTimerHandle RoamBehavior;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess))
	TObjectPtr<ULemmDollActionBase> CurrentAction;
	
public:
	ALemmDollAIController();

	void OnRoamCompleted(FAIRequestID FaiRequestID, const FPathFollowingResult& PathFollowingResult);
	void RequestRoam();

	virtual void BeginPlay() override;
	
	static FORCEINLINE float GetDefaultRoamingRadius()
	{
		return 5000.0576f;
	}
};
