#include "Core/LemmGameStateBase.h"

#include "Core/LemmVictoryComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmGameStateBase)

FName ALemmGameStateBase::VictoryName("VictoryManager");

ALemmGameStateBase::ALemmGameStateBase()
{
	VictoryComponent = CreateDefaultSubobject<ULemmVictoryComponent>(VictoryName);
}

void ALemmGameStateBase::CollectDoll()
{
	VictoryComponent->IncrementCollectedDollCount();
	OnDollCollected.Broadcast(VictoryComponent->GetCollectedDollCount());
}
void ALemmGameStateBase::LoseDoll()
{
	VictoryComponent->IncrementLostDollCount();
	OnDollLost.Broadcast(VictoryComponent->GetLostDollCount());
}