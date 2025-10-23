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
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = TArray<TEnumAsByte<EObjectTypeQuery>>();
	TArray<AActor*>						  IgnoreList = TArray<AActor*>();
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery3);
	FHitResult Hit;
	if (UKismetSystemLibrary::SphereTraceSingleForObjects(this, SpellStart, SpellEnd, 50.f, ObjectTypes, false, IgnoreList, EDrawDebugTrace::ForDuration, Hit, true, FLinearColor(.1f, .4f, .4f), FLinearColor(1.f, .5f, .5f), .5f) == true)
	{
		if (Hit.GetActor()->Implements<ULemmMagicAffectable>() == false)
		{
			return;
		}
		UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Magic connected!")), true, true, FLinearColor(.15f, 1.f, .4f), 3.5f, FName(__func__));
		ILemmMagicAffectable::Execute_BeginReceiveMagic(Hit.GetActor(), NextSpell);
	}
}
