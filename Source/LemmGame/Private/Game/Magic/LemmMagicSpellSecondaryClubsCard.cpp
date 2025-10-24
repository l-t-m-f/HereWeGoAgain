#include "Game/Magic/LemmMagicSpellSecondaryClubsCard.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryClubsCard)

ULemmMagicSpellSecondaryClubsCard::ULemmMagicSpellSecondaryClubsCard()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 50.f;
	SpellRange = 755.f;
}

void ULemmMagicSpellSecondaryClubsCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
}