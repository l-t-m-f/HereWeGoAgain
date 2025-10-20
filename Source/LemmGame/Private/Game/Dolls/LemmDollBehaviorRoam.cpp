#include "Game/Dolls/LemmDollBehaviorRoam.h"

#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NavigationSystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorRoam)

ULemmDollBehaviorRoam::ULemmDollBehaviorRoam()
	: Destination(FVector::ZeroVector)
{
	SetTaskExecutionFrequency(5.f);
}

void ULemmDollBehaviorRoam::UnregisterBehavior()
{
	AAIController*			 OwningAIController = GetOwningDoll()->GetController<AAIController>();
	UPathFollowingComponent* PFollowComp = OwningAIController->GetPathFollowingComponent();
	PFollowComp->OnRequestFinished.Remove(OnRoamRequestFinishedDelegate);
	StopExecutingBehavior();
	OwningAIController->StopMovement();
	Super::UnregisterBehavior();
}

void ULemmDollBehaviorRoam::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
	UPathFollowingComponent* PFollowComp = GetOwningDoll()->GetController<AAIController>()->GetPathFollowingComponent();
	OnRoamRequestFinishedDelegate = PFollowComp->OnRequestFinished.AddUObject(this, &ULemmDollBehaviorRoam::OnRoamRequestFinished);

	GetOwningDoll()->LandedDelegate.AddDynamic(this, &ULemmDollBehaviorRoam::OnOwningPawnLanded);
}

void ULemmDollBehaviorRoam::BehaviorTasks()
{
	if (const UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		if (FNavLocation Result; NavSys->GetRandomReachablePointInRadius(GetOwningDoll()->GetActorLocation(), GetDefaultRoamingRadius(), Result) == true)
		{
			Destination = Result.Location;
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(GetOwningDoll()->GetController(), Destination);
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Moving to %s."), *Destination.ToCompactString()), true, true, FLinearColor(.0f, .64f, .67f), 3.5f, FName(__func__));
		}
		else
		{
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Failed to find random reachable point for roaming!")), true, true, FLinearColor(.90f, .18f, .0f), 3.5f, FName(__func__));
		}
	}
}

void ULemmDollBehaviorRoam::OnRoamRequestFinished(FAIRequestID FaiRequestID, const FPathFollowingResult& PathFollowingResult)
{
	BehaviorTasks();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Owning controller of the roam behavior path request completed with '%s'."), PathFollowingResult.IsSuccess() ? TEXT("success") : TEXT("failure")), true, true, FLinearColor(.67f, .14f, .55f), 3.5f, FName(__func__));
}

void ULemmDollBehaviorRoam::OnOwningPawnLanded(const FHitResult& Hit)
{
	BehaviorTasks();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Owning pawn of the roam behavior landed! Performing tasks again.")), true, true, FLinearColor(.67f, .14f, .55f), 3.5f, FName(__func__));
}