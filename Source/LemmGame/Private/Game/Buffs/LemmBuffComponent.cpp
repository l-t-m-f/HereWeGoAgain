#include "Game/Buffs/LemmBuffComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

ULemmBuffComponent::ULemmBuffComponent()
{
	Buffs = TMap<FGameplayTag, FTimerHandle>();
}

FLemmSpeedBuffHeadFragment ULemmBuffComponent::ApplySpeedBuff(const FLemmSpeedBuff& SpeedBuff)
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (FTimerHandle CurrentBuff = Buffs.FindRef(SpeedBuff.HeadFragment.BuffTag); TimerManager.IsTimerActive(CurrentBuff) == true)
	{
		if (SpeedBuff.bInfinite == false)
		{
			TimerManager.ClearTimer(CurrentBuff);
		}
	}
	else
	{
		RegisteredCharacterMovement->MaxFlySpeed += SpeedBuff.HeadFragment.MaxSpeedBuff;
		RegisteredCharacterMovement->BrakingDecelerationFlying += SpeedBuff.HeadFragment.BrakingDecelerationBuff;
	}
	FTimerHandle NewBuff = FTimerHandle();
	if (SpeedBuff.bInfinite == false)
	{
		FTimerDelegate TimerDel;
		TimerDel.BindUObject(this, &ULemmBuffComponent::ClearSpeedBuff, SpeedBuff.HeadFragment);
		TimerManager.SetTimer(NewBuff, TimerDel, SpeedBuff.Duration, false);
	}
	else
	{
		TimerManager.SetTimer(NewBuff, FTimerDelegate(), 1.f, true);
	}
	Buffs.Add(SpeedBuff.HeadFragment.BuffTag, NewBuff);
	return SpeedBuff.HeadFragment;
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
