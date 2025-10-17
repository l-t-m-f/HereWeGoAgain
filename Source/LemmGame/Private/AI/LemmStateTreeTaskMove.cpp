#include "AI/LemmStateTreeTaskMove.h"

#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "StateTreeExecutionContext.h"

ULemmStateTreeTaskMove::ULemmStateTreeTaskMove(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()) : Super(ObjectInitializer)
{
	bShouldCallTick = true;
	bConsideredForCompletion = true;
	bCanEditConsideredForCompletion = true;
	bHasExitState = true;
	bHasStateCompleted = true;
}

EStateTreeRunStatus ULemmStateTreeTaskMove::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("State tree - Enter state!")), true, true, FColor::Cyan, 3.5f, FName(__func__));
	InternalContextOwningCharacter = Cast<ACharacter>(Context.GetOwner());
	return Super::EnterState(Context, Transition);
}

void ULemmStateTreeTaskMove::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("State tree - Exit state!")), true, true, FColor::Red, 3.5f, FName(__func__));
	Super::ExitState(Context, Transition);
}

void ULemmStateTreeTaskMove::StateCompleted(FStateTreeExecutionContext& Context, const EStateTreeRunStatus CompletionStatus, const FStateTreeActiveStates& CompletedActiveStates)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("State tree - State completed!")), true, true, FColor::Silver, 3.5f, FName(__func__));
	Super::StateCompleted(Context, CompletionStatus, CompletedActiveStates);
}

EStateTreeRunStatus ULemmStateTreeTaskMove::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("State tree - Tick!")), true, true, FColor::Yellow, 3.5f, FName(__func__));
	//FinishTask();
	const FVector MoveDirection = UKismetMathLibrary::NegateVector(InternalContextOwningCharacter->GetActorRightVector());
	InternalContextOwningCharacter->AddMovementInput(MoveDirection, 1.f);
	return Super::Tick(Context, DeltaTime);
}