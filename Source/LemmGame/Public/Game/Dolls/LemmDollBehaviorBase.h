#pragma once

#include "LemmDollBehaviorBase.generated.h"

class ALemmCharacterDoll;

UCLASS(Abstract)
class ULemmDollBehaviorBase : public UObject
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FTimerHandle TaskExecutionLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float TaskExecutionFrequency;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<ALemmCharacterDoll> OwningDoll;

public:
	ULemmDollBehaviorBase();

	virtual void UnregisterBehavior();
	virtual void RegisterBehavior(ALemmCharacterDoll* InDoll);

	virtual void ExecuteBehavior();
	virtual void StopExecutingBehavior();

	void SetTaskExecutionFrequency(const float InValue);

protected:
	virtual void			   BehaviorTasks();

	FORCEINLINE ALemmCharacterDoll* GetOwningDoll() const { return OwningDoll; }
};