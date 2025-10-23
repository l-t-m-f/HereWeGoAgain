#pragma once

#include "AITypes.h"
#include "LemmDollBehaviorBase.h"
#include "Navigation/PathFollowingComponent.h"

#include "LemmDollBehaviorRoamSafe.generated.h"

class ALemmCharacterDoll;

UCLASS()
class ULemmDollBehaviorRoamSafe : public ULemmDollBehaviorBase
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FVector Destination;

	FDelegateHandle OnRoamRequestFinishedDelegate;
	
public:
	ULemmDollBehaviorRoamSafe();

	virtual void UnregisterBehavior() override;
	virtual void RegisterBehavior(ALemmCharacterDoll* InDoll) override;

	void OnRoamRequestFinished(FAIRequestID FaiRequestID, const FPathFollowingResult& PathFollowingResult);
	
	UFUNCTION()
	void		 OnOwningPawnLanded(const FHitResult& Hit);

protected:
	virtual void			 BehaviorTasks() override;

	static FORCEINLINE float GetDefaultRoamingRadius() { return 4999.3764f; }
};