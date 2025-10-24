#include "Game/Magic/LemmMagicSpellSecondarySpadesCard.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellSecondarySpadesCard)

ULemmMagicSpellSecondarySpadesCard::ULemmMagicSpellSecondarySpadesCard()
{
}

void ULemmMagicSpellSecondarySpadesCard::DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal)
{
	Super::DoSpellEffect(Source, Target, SpellNormal);
	if (ACharacter* AsCharacter = Cast<ACharacter>(Target); IsValid(AsCharacter) == true)
	{
		if (ACharacter* SourceAsCharacter = Cast<ACharacter>(Source); IsValid(SourceAsCharacter) == true)
		{
			constexpr float LaunchForce(950.f);
			constexpr float LaunchHeight(850.f);
			const FVector	LaunchVelocity = UKismetMathLibrary::NegateVector(SourceAsCharacter->GetControlRotation().Vector()) * LaunchForce + FVector(0.f, 0.f, LaunchHeight);
			AsCharacter->LaunchCharacter(LaunchVelocity, true, true);
			Target->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
		}
	}
}