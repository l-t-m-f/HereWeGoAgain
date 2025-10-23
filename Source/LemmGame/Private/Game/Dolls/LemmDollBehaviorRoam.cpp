#include "Game/Dolls/LemmDollBehaviorRoam.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NavigationSystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorRoam)

ULemmDollBehaviorRoam::ULemmDollBehaviorRoam()
	: Destination(FRotator::ZeroRotator)
{
	SetTaskExecutionFrequency(2.f);
}

void ULemmDollBehaviorRoam::UnregisterBehavior()
{
	GetOwningDoll()->LandedDelegate.Remove(this, FName("OnOwningPawnLanded"));
	GetOwningDoll()->SetRoamingEnabled(false);
	GetOwningDoll()->SetRoamingDirection(FVector::ZeroVector);
	Super::UnregisterBehavior();
}

void ULemmDollBehaviorRoam::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
	GetOwningDoll()->SetRoamingEnabled(true);
	GetOwningDoll()->LandedDelegate.AddDynamic(this, &ULemmDollBehaviorRoam::OnOwningPawnLanded);
}

void ULemmDollBehaviorRoam::BehaviorTasks()
{
	Destination = FRotator(0.f, FMath::RandRange(-180.f, 180.f), 0.f);
	const FVector Direction = UKismetMathLibrary::Conv_RotatorToVector(Destination);
	GetOwningDoll()->SetRoamingDirection(Direction);
}

void ULemmDollBehaviorRoam::OnOwningPawnLanded(const FHitResult& Hit)
{
	BehaviorTasks();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Owning pawn of the roam behavior landed! Performing tasks again.")), true, true, FLinearColor(.67f, .14f, .55f), 3.5f, FName(__func__));
}