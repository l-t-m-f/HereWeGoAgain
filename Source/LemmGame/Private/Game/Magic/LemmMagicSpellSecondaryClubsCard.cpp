#include "Game/Magic/LemmMagicSpellSecondaryClubsCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorDigForward.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryClubsCard)

ULemmMagicSpellSecondaryClubsCard::ULemmMagicSpellSecondaryClubsCard()
{
}

void ULemmMagicSpellSecondaryClubsCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorDigForward::StaticClass());
}