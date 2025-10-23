#include "Game/Magic/LemmMagicSpellClubs.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellClubs)

ULemmMagicSpellClubs::ULemmMagicSpellClubs()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 50.f;
	SpellRange = 755.f;
}

void ULemmMagicSpellClubs::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
}