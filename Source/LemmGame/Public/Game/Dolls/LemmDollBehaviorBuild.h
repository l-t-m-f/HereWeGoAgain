#pragma once
#include "LemmDollBehaviorBase.h"

#include "LemmDollBehaviorBuild.generated.h"

class ALemmDollStaircase;

UCLASS()
class ULemmDollBehaviorBuild : public ULemmDollBehaviorBase
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess))
	TObjectPtr<ALemmDollStaircase> BuiltStaircase;

public:
	ULemmDollBehaviorBuild();

	virtual void UnregisterBehavior() override;
	virtual void RegisterBehavior(ALemmCharacterDoll* InDoll) override;

	virtual void ExecuteBehavior() override;
	
protected:
	virtual void BehaviorTasks() override;
};