#include "Game/Magic/LemmMagicSpellSecondaryHeartsCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryHeartsCard)

ULemmMagicSpellSecondaryHeartsCard::ULemmMagicSpellSecondaryHeartsCard()
{
}

void ULemmMagicSpellSecondaryHeartsCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorBuild::StaticClass());
}