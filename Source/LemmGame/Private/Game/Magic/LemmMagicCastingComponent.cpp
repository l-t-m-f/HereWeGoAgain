#include "Game/Magic/LemmMagicCastingComponent.h"

#include "Game/Magic/LemmMagicAffectable.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicCastingComponent)

ULemmMagicCastingComponent::ULemmMagicCastingComponent()
	: SpellCastTime(.75f)
{
	
}

void ULemmMagicCastingComponent::PostInitProperties()
{
	OwningPawn = Cast<APawn>(GetOwner());
}

bool ULemmMagicCastingComponent::CanCastNextSpell() const
{
	return true;
}

void ULemmMagicCastingComponent::TryCastNextSpell()
{
	if (CanCastNextSpell() == true)
	{
		K2_DoNextSpellDecorativeEffect();
		FTimerManager& TimerManager = GetWorld()->GetTimerManager();
		FTimerDelegate SpellDelegate = FTimerDelegate();
		SpellDelegate.BindUObject(this, &ULemmMagicCastingComponent::TryConnectNextSpell);
		TimerManager.SetTimer(SpellCast, SpellDelegate, SpellCastTime, false);
	}
}

void ULemmMagicCastingComponent::TryConnectNextSpell()
{
	FCollisionObjectQueryParams Params = FCollisionObjectQueryParams();
	Params.AddObjectTypesToQuery(ECC_GameTraceChannel1);
	constexpr float FrontDist(20.f);
	constexpr float EndDist(500.f);
	constexpr float EndHeight(120.f);
	const FVector	ForwardVector = UKismetMathLibrary::Quat_VectorForward(OwningPawn->GetControlRotation().Quaternion());
	const FVector	Front = ForwardVector * FrontDist;
	const FVector	Start = OwningPawn->GetActorLocation() + Front;
	const FVector	End = Start + ForwardVector * EndDist + FVector(0.f, 0.f, EndHeight);
	const UWorld*	World = GetWorld();
	DrawDebugLine(World, Start, End, FColor::Orange, false, 2.f, false, 4.f);
	if (FHitResult Hit; World->LineTraceSingleByObjectType(Hit, Start, End, Params) == true && Hit.bBlockingHit == true)
	{
		UKismetSystemLibrary::PrintString(World, FString::Printf(TEXT("Magic connected!")), true, true, FLinearColor(.15f, 1.f, .4f), 3.5f, FName(__func__));
		ILemmMagicAffectable::Execute_BeginReceiveMagic(Hit.GetActor(), NextSpell);
	}
}
