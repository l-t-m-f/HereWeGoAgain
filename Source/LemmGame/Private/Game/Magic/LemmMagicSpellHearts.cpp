#include "Game/Magic/LemmMagicSpellHearts.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellHearts)

ULemmMagicSpellHearts::ULemmMagicSpellHearts()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellHearts::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorBuild::StaticClass());
	
}