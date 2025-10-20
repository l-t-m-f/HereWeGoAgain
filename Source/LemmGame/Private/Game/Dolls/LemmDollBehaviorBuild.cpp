#include "Game/Dolls/LemmDollBehaviorBuild.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Dolls/LemmDollStaircase.h"

ULemmDollBehaviorBuild::ULemmDollBehaviorBuild()
{
	SetTaskExecutionFrequency(1.f);
	BuiltStaircase = nullptr;
}

void ULemmDollBehaviorBuild::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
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
}

void ULemmDollBehaviorBuild::BehaviorTasks()
{
	Super::BehaviorTasks();
	BuiltStaircase->BuildStep();
}
