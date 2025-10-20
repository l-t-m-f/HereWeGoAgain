#include "Game/Dolls/LemmDollAIController.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Dolls/LemmDollBehaviorBase.h"
#include "NavigationSystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollAIController)

ALemmDollAIController::ALemmDollAIController() {}

void ALemmDollAIController::SetCurrentBehavior(const TSubclassOf<ULemmDollBehaviorBase> BehaviorClass)
{
	ULemmDollBehaviorBase *NewBehavior = NewObject<ULemmDollBehaviorBase>(this, BehaviorClass);
	NewBehavior->RegisterBehavior(GetPawn<ALemmCharacterDoll>());
	CurrentBehavior = NewBehavior;
}
