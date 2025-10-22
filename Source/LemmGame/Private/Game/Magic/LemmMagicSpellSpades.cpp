#include "Game/Magic/LemmMagicSpellSpades.h"

#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSpades)

ULemmMagicSpellSpades::ULemmMagicSpellSpades()
{
	SpellCastTime = .75f;
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellSpades::DoSpellEffect(AActor* Source, APawn* Target)
{
	Super::DoSpellEffect(Source, Target);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		constexpr float LaunchForce(4000.f);
		constexpr float LaunchHeight(850.f);
		FRotator		SpellAngle = UKismetMathLibrary::FindRelativeLookAtRotation(Source->GetActorTransform(), Target->GetActorLocation());
		SpellAngle.Pitch = 0.f;
		SpellAngle.Roll = 0.f;
		const FVector LaunchVelocity = UKismetMathLibrary::Conv_RotatorToVector(SpellAngle) * LaunchForce + FVector(0.f, 0.f, LaunchHeight);
		AsCharacter->LaunchCharacter(LaunchVelocity, true, true);
		// Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
	}
}