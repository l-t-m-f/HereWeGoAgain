#include "Game/Magic/LemmMagicSpellSecondaryBlankCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondaryBlankCard)

ULemmMagicSpellSecondaryBlankCard::ULemmMagicSpellSecondaryBlankCard()
{
}

void ULemmMagicSpellSecondaryBlankCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		constexpr float LaunchForce(660.f);
		constexpr float LaunchHeight(1250.f);
		const FVector	LaunchVelocity = UKismetMathLibrary::NegateVector(SpellNormal) * LaunchForce + FVector(0.f, 0.f, LaunchHeight);
		AsCharacter->LaunchCharacter(LaunchVelocity, true, true);
		Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
	}
}