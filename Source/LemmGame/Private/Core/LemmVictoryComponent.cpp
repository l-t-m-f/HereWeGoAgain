#include "Core/LemmVictoryComponent.h"

#include "Kismet/KismetSystemLibrary.h"

ULemmVictoryComponent::ULemmVictoryComponent()
	: CollectedDollCount(0)
	, LostDollCount(0)
	, NeededToWin(30)
	, TotalDolls(50)
{
	
}

void ULemmVictoryComponent::IncrementCollectedDollCount()
{
	CollectedDollCount++;
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Doll collected! New total is %d!"), CollectedDollCount), true, true, FLinearColor::Yellow, 3.5f, FName(__func__));
}

void ULemmVictoryComponent::IncrementLostDollCount()
{
	LostDollCount++;
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Doll lost! New loss count is %d!"), LostDollCount), true, true, FLinearColor(.66f, .8f, .2f), 3.5f, FName(__func__));
}