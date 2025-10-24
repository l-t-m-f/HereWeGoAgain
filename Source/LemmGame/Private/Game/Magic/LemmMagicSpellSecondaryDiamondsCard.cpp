#include "Game/Magic/LemmMagicSpellSecondaryDiamondsCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorDigDown.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryDiamondsCard)

ULemmMagicSpellSecondaryDiamondsCard::ULemmMagicSpellSecondaryDiamondsCard()
{
}

void ULemmMagicSpellSecondaryDiamondsCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorDigDown::StaticClass());
	
}