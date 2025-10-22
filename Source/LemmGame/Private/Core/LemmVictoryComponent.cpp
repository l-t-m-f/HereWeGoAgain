#include "Core/LemmVictoryComponent.h"

#include "Kismet/KismetSystemLibrary.h"

ULemmVictoryComponent::ULemmVictoryComponent()
	: CollectedDolls(0)
	, LossDolls(0)
	, NeededToWin(30)
	, TotalDolls(50)
{
}

void ULemmVictoryComponent::CollectDoll()
{
	CollectedDolls++;
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Doll collected! New total is %d!"), CollectedDolls), true, true, FLinearColor::Yellow, 3.5f, FName(__func__));
}