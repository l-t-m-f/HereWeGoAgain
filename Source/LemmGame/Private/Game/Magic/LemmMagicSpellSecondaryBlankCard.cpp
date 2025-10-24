#include "Game/Magic/LemmMagicSpellSecondaryBlankCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/Character.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryBlankCard)

ULemmMagicSpellSecondaryBlankCard::ULemmMagicSpellSecondaryBlankCard()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellSecondaryBlankCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		constexpr float LaunchForce(1500.f);
		AsCharacter->LaunchCharacter(Target->GetActorUpVector() * LaunchForce, true, true);
		Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
	}
}