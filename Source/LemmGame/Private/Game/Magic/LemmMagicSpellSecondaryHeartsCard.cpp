#include "Game/Magic/LemmMagicSpellSecondaryHeartsCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryHeartsCard)

ULemmMagicSpellSecondaryHeartsCard::ULemmMagicSpellSecondaryHeartsCard()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellSecondaryHeartsCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorBuild::StaticClass());
}