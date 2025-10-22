#include "Game/Magic/LemmMagicCastingComponent.h"

#include "Game/Magic/LemmMagicAffectable.h"
#include "Game/Magic/LemmMagicSpellSpades.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicCastingComponent)

ULemmMagicCastingComponent::ULemmMagicCastingComponent() {}

void ULemmMagicCastingComponent::BeginPlay()
{
	Super::BeginPlay();

	SetNextSpellMagic(ULemmMagicCastingComponent::GetDefaultMagic());
}

void ULemmMagicCastingComponent::SetNextSpellMagic(const TSubclassOf<ULemmMagicSpellBase> SpellClass)
{
	NextSpell = NewObject<ULemmMagicSpellBase>(this, SpellClass, FName(SpellClass->GetName()));
	NextSpell->SetCastSource(GetOwner());
}

void ULemmMagicCastingComponent::TryCastNextSpell()
{
	if (CanCastNextSpell() == true)
	{
		K2_DoMagicCastBlueprintDecorativeEffect();

		constexpr float PreviewTraceThickness(2.5f);
		const FVector	ForwardVector = UKismetMathLibrary::Quat_VectorForward(OwningPawn->GetControlRotation().Quaternion());
		const FVector	Front = ForwardVector * NextSpell->GetSpellCastDistance();
		SpellStart = OwningPawn->GetActorLocation() + Front;
		SpellEnd = SpellStart + ForwardVector * NextSpell->GetSpellRange() + FVector(0.f, 0.f, NextSpell->GetSpellCastHeight());
		DrawDebugLine(GetWorld(), SpellStart, SpellEnd, FColor::Yellow, false, NextSpell->GetSpellCastTime(), false, PreviewTraceThickness);

		FTimerManager& TimerManager = GetWorld()->GetTimerManager();
		FTimerDelegate SpellDelegate = FTimerDelegate();
		SpellDelegate.BindUObject(this, &ULemmMagicCastingComponent::TryConnectNextSpell);
		TimerManager.SetTimer(SpellCast, SpellDelegate, NextSpell->GetSpellCastTime(), false);
	}
}
void ULemmMagicCastingComponent::SetOwningPawn(APawn* InPawn)
{
	OwningPawn = InPawn;
}

bool ULemmMagicCastingComponent::CanCastNextSpell() const
{
	return true;
}

void ULemmMagicCastingComponent::TryConnectNextSpell()
{
	const UWorld*				World = GetWorld();
	FCollisionObjectQueryParams Params = FCollisionObjectQueryParams();
	Params.AddObjectTypesToQuery(ECC_GameTraceChannel1);
	Params.AddObjectTypesToQuery(ECC_Pawn);
	if (FHitResult Hit; World->LineTraceSingleByObjectType(Hit, SpellStart, SpellEnd, Params) == true && Hit.bBlockingHit == true)
	{
		if (Hit.GetActor()->Implements<ULemmMagicAffectable>() == false)
		{
			return;
		}
		constexpr float ConnectTraceThickness(4.f);
		constexpr float ConnectTraceDuration(.33f);
		DrawDebugLine(GetWorld(), SpellStart, SpellEnd, FColor::Green, false, ConnectTraceDuration, false, ConnectTraceThickness);
		UKismetSystemLibrary::PrintString(World, FString::Printf(TEXT("Magic connected!")), true, true, FLinearColor(.15f, 1.f, .4f), 3.5f, FName(__func__));
		ILemmMagicAffectable::Execute_BeginReceiveMagic(Hit.GetActor(), NextSpell);
	}
}
