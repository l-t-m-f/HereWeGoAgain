#include "Game/Dolls/LemmDollAIController.h"

#include "AI/NavigationSystemBase.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Navigation/PathFollowingComponent.h"
#include "NavigationSystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollAIController)

ALemmDollAIController::ALemmDollAIController()
{
	UPathFollowingComponent* PFollowComp = GetPathFollowingComponent();
	PFollowComp->OnRequestFinished.AddUObject(this, &ALemmDollAIController::OnRoamCompleted);
}
void ALemmDollAIController::OnRoamCompleted(FAIRequestID FaiRequestID, const FPathFollowingResult& PathFollowingResult)
{
	RequestRoam();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Roam completed with '%s'."), PathFollowingResult.IsSuccess() ? TEXT("success") : TEXT("failure")), true, true, FLinearColor(.67f, .14f, .55f), 3.5f, FName(__func__));
}

void ALemmDollAIController::RequestRoam()
{
	if (const UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		if (FNavLocation Result; NavSys->GetRandomReachablePointInRadius(GetPawn()->GetActorLocation(), GetDefaultRoamingRadius(), Result) == true)
		{
			Destination = Result.Location;
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, Destination);
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Moving to %s."), *Destination.ToCompactString()), true, true, FLinearColor(.0f, .64f, .67f), 3.5f, FName(__func__));
		}
		else
		{
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Failed to find random reachable point for roaming!")), true, true, FLinearColor(.90f, .18f, .0f), 3.5f, FName(__func__));
		}
	}
}
void ALemmDollAIController::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(RoamBehavior, this, &ALemmDollAIController::RequestRoam, 6.f, true);
}
