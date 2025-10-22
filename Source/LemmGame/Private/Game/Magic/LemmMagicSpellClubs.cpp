#include "Game/Magic/LemmMagicSpellClubs.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellClubs)

ULemmMagicSpellClubs::ULemmMagicSpellClubs()
{
	SpellCastTime = .5f;
	SpellCastDistance = 20.f;
	SpellCastHeight = 50.f;
	SpellRange = 755.f;
}

void ULemmMagicSpellClubs::DoSpellEffect(AActor *Source, APawn* Target)
{
	Super::DoSpellEffect(Source, Target);
}