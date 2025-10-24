#include "Game/Magic/LemmMagicSpellPrimary.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellPrimary)

class ALemmDollAIController;
ULemmMagicSpellPrimary::ULemmMagicSpellPrimary()
{
}

void ULemmMagicSpellPrimary::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		constexpr float LaunchForce(1200.f);
		constexpr float LaunchHeight(750.f);
		const FVector	LaunchVelocity = UKismetMathLibrary::NegateVector(SpellNormal) * LaunchForce + FVector(0.f, 0.f, LaunchHeight);
		AsCharacter->LaunchCharacter(LaunchVelocity, true, true);
		Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
	}
}