#include "Game/Dolls/LemmDollBehaviorBase.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Dolls/LemmDollAIController.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorBase)

ULemmDollBehaviorBase::ULemmDollBehaviorBase()
	: TaskExecutionFrequency(0.f)
{
}

void ULemmDollBehaviorBase::UnregisterBehavior()
{
	StopExecutingBehavior();
	ConditionalBeginDestroy();
}

void ULemmDollBehaviorBase::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	OwningDoll = InDoll;
	if (ULemmDollBehaviorBase* OldBehavior = OwningDoll->GetController<ALemmDollAIController>()->GetCurrentBehavior(); IsValid(OldBehavior))
	{
		OldBehavior->UnregisterBehavior();
	}
}

void ULemmDollBehaviorBase::ExecuteBehavior()
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(TaskExecutionLoop, this, &ULemmDollBehaviorBase::BehaviorTasks, TaskExecutionFrequency, true);
}

void ULemmDollBehaviorBase::StopExecutingBehavior()
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.ClearTimer(TaskExecutionLoop);
	TaskExecutionLoop.Invalidate();
}

void ULemmDollBehaviorBase::SetTaskExecutionFrequency(const float InValue)
{
	TaskExecutionFrequency = InValue;
}

void ULemmDollBehaviorBase::BehaviorTasks()
{
	UKismetSystemLibrary::PrintWarning(FString::Printf(TEXT("Using base doll behavior tasks!")));
}
