#include "Game/Magic/LemmMagicSpellDiamonds.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorDig.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellDiamonds)

ULemmMagicSpellDiamonds::ULemmMagicSpellDiamonds()
{
	SpellCastTime = .75f;
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellDiamonds::DoSpellEffect(AActor *Source, APawn* Target)
{
	Super::DoSpellEffect(Source, Target);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorDig::StaticClass());
	
}