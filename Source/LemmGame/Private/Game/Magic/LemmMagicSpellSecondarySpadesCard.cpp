#include "Game/Magic/LemmMagicSpellSecondarySpadesCard.h"

#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondarySpadesCard)

ULemmMagicSpellSecondarySpadesCard::ULemmMagicSpellSecondarySpadesCard()
{
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellSecondarySpadesCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		constexpr float LaunchForce(1000.f);
		constexpr float LaunchHeight(560.f);
		const FVector	LaunchVelocity = UKismetMathLibrary::NegateVector(SpellNormal) * LaunchForce + FVector(0.f, 0.f, LaunchHeight);
		AsCharacter->LaunchCharacter(LaunchVelocity, true, true);
	}
}