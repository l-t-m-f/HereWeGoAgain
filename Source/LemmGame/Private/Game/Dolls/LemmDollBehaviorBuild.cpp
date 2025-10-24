#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Dolls/LemmDollStaircase.h"
#include "GameFramework/CharacterMovementComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorBuild)

ULemmDollBehaviorBuild::ULemmDollBehaviorBuild()
{
	SetTaskExecutionFrequency(1.f);
	BuiltStaircase = nullptr;
}
void ULemmDollBehaviorBuild::UnregisterBehavior()
{
	GetOwningDoll()->SetRoamingEnabled(false);
	GetOwningDoll()->SetRoamingDirection(FVector::ZeroVector);
	GetOwningDoll()->GetCharacterMovement()->MaxWalkSpeed = ALemmCharacterDoll::GetDefaultMaxWalkSpeed();
	Super::UnregisterBehavior();
}

void ULemmDollBehaviorBuild::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
	GetOwningDoll()->SetRoamingEnabled(true);
}

void ULemmDollBehaviorBuild::ExecuteBehavior()
{
	Super::ExecuteBehavior();
	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector	OwnerLocation = GetOwningDoll()->GetActorLocation();
	const FRotator	OwnerRotation = GetOwningDoll()->GetActorRotation();
	const FVector	OwnerFront = GetOwningDoll()->GetActorForwardVector();
	constexpr float BuildDistance(45.f);
	const FVector	BuildLocation = OwnerLocation + (OwnerFront * BuildDistance);
	BuiltStaircase = GetWorld()->SpawnActor<ALemmDollStaircase>(BuildLocation, OwnerRotation, SpawnParams);
	GetOwningDoll()->SetRoamingDirection(OwnerFront);
	GetOwningDoll()->GetCharacterMovement()->MaxWalkSpeed = 15.f;
}

void ULemmDollBehaviorBuild::BehaviorTasks()
{
	if (BuiltStaircase->BuildStep() == false)
	{
		GetOwningDoll()->GetController<ALemmDollAIController>()->SetCurrentBehavior(ULemmDollBehaviorRoam::StaticClass());
	}
}
