#include "Game/Magic/LemmMagicSpellHearts.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellHearts)

ULemmMagicSpellHearts::ULemmMagicSpellHearts()
{
	SpellCastTime = .75f;
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellHearts::DoSpellEffect(AActor *Source, APawn* Target)
{
	Super::DoSpellEffect(Source, Target);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorBuild::StaticClass());
	
}