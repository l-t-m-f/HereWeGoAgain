#pragma once
#include "Game/Dolls/LemmDollBehaviorBase.h"

#include "LemmDollBehaviorDigForward.generated.h"

UCLASS()
class ULemmDollBehaviorDigForward : public ULemmDollBehaviorBase
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	FVector TraceStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	FVector TraceEnd;
	
	UPROPERTY(VisibleAnywhere)
	FTimerHandle DigTask;
	
	
public:
	ULemmDollBehaviorDigForward();

	virtual void UnregisterBehavior() override;
	virtual void RegisterBehavior(ALemmCharacterDoll* InDoll) override;

	virtual void ExecuteBehavior() override;
	
protected:
	virtual void BehaviorTasks() override;

private:
	void TryConnectDig();
	
};
