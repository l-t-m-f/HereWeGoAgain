#include "Game/Magic/LemmMagicSpellDiamonds.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorDig.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellDiamonds)

ULemmMagicSpellDiamonds::ULemmMagicSpellDiamonds()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellDiamonds::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorDig::StaticClass());
	
}