#pragma once

#include "AIController.h"

#include "LemmAIController.generated.h"

UCLASS()
class ALemmAIController : public AAIController
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	FVector Destination;

	UPROPERTY(VisibleAnywhere)
	FTimerHandle RoamBehavior;
	
public:
	ALemmAIController();

	void OnRoamCompleted(FAIRequestID FaiRequestID, const FPathFollowingResult& PathFollowingResult);
	void RequestRoam();

	virtual void BeginPlay() override;
	
	static FORCEINLINE float GetDefaultRoamingRadius()
	{
		return 5000.0576f;
	}
};
