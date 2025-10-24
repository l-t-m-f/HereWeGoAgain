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
	Points += 200;	
	OnDollCollected.Broadcast(VictoryComponent->GetCollectedDollCount());
	OnPointsChanged.Broadcast(Points);
}
void ALemmGameStateBase::LoseDoll()
{
	VictoryComponent->IncrementLostDollCount();
	OnDollLost.Broadcast(VictoryComponent->GetLostDollCount());
}

void ALemmGameStateBase::PickUpCard(int32 SpellID)
{
	Points += 10;	
	OnPointsChanged.Broadcast(Points);
	OnCardPickedUp.Broadcast(SpellID);
}