#pragma once

#include "Blueprint/StateTreeTaskBlueprintBase.h"

#include "LemmStateTreeTaskMove.generated.h"

UCLASS()
class ULemmStateTreeTaskMove : public UStateTreeTaskBlueprintBase
{
	
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere)
	TWeakObjectPtr<ACharacter> InternalContextOwningCharacter;
	
public:
	ULemmStateTreeTaskMove(const FObjectInitializer& ObjectInitializer);
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) override;
	
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) override;

	virtual void StateCompleted(FStateTreeExecutionContext& Context, const EStateTreeRunStatus CompletionStatus, const FStateTreeActiveStates& CompletedActiveStates) override;
	
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;
};
