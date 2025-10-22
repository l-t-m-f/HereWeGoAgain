#include "Game/Buffs/LemmBuffComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

ULemmBuffComponent::ULemmBuffComponent()
{
	Buffs = TMap<FGameplayTag, FTimerHandle>();
}

void ULemmBuffComponent::ApplySpeedBuff(const FLemmSpeedBuff& SpeedBuff)
{
	RegisteredCharacterMovement->MaxFlySpeed += SpeedBuff.HeadFragment.MaxSpeedBuff;
	RegisteredCharacterMovement->BrakingDecelerationFlying += SpeedBuff.HeadFragment.BrakingDecelerationBuff;
	FTimerHandle   NewBuff = FTimerHandle();
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	FTimerDelegate TimerDel;
	TimerDel.BindUObject(this, &ULemmBuffComponent::ClearSpeedBuff, SpeedBuff.HeadFragment);
	TimerManager.SetTimer(NewBuff, TimerDel, SpeedBuff.Duration, false);
	Buffs.Add(SpeedBuff.HeadFragment.BuffTag, NewBuff);
}

void ULemmBuffComponent::ClearSpeedBuff(const FLemmSpeedBuffHeadFragment SpeedBuff)
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	FTimerHandle   BuffToClear = Buffs.FindRef(SpeedBuff.BuffTag);
	TimerManager.ClearTimer(BuffToClear);
	RegisteredCharacterMovement->MaxFlySpeed -= SpeedBuff.MaxSpeedBuff;
	RegisteredCharacterMovement->BrakingDecelerationFlying -= SpeedBuff.BrakingDecelerationBuff;
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Buff cleared from player!")), true, true, FLinearColor(.22f, .62f, .55f), 3.5f, FName(__func__));
	Buffs.FindAndRemoveChecked(SpeedBuff.BuffTag);
}

void ULemmBuffComponent::BeginPlay()
{
	Super::BeginPlay();
	RegisteredCharacterMovement = GetOwner()->GetComponentByClass<UCharacterMovementComponent>();
}