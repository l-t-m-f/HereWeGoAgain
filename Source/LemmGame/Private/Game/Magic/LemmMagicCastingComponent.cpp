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
		OwningPawn->FaceRotation(OwningPawn->GetControlRotation());
		K2_DoSpellCastBlueprintDecorativeEffect();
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

void ULemmMagicCastingComponent::CastNextSpell()
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = TArray<TEnumAsByte<EObjectTypeQuery>>();
	TArray<AActor*>						  IgnoreList = TArray<AActor*>();
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery3);
	const FVector ForwardVector = UKismetMathLibrary::Quat_VectorForward(OwningPawn->GetControlRotation().Quaternion());
	const FVector Front = ForwardVector * NextSpell->GetSpellCastDistance();
	SpellStart = OwningPawn->GetActorLocation() + Front;
	SpellEnd = SpellStart + ForwardVector * NextSpell->GetSpellRange() + FVector(0.f, 0.f, NextSpell->GetSpellCastHeight());

	if (TArray<FHitResult> Hits; UKismetSystemLibrary::SphereTraceMultiForObjects(this, SpellStart, SpellEnd, 50.f, ObjectTypes, false, IgnoreList, EDrawDebugTrace::ForDuration, Hits, true, FLinearColor(.1f, .4f, .4f), FLinearColor(1.f, .5f, .5f), .5f) == true)
	{
		for (const FHitResult& Hit : Hits)
		{
			if (Hit.GetActor()->Implements<ULemmMagicAffectable>() == false)
			{
				continue;
			}
			ILemmMagicAffectable::Execute_BeginReceiveMagic(Hit.GetActor(), NextSpell, Hit.ImpactNormal);
		}
		UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Magic connected!")), true, true, FLinearColor(.15f, 1.f, .4f), 3.5f, FName(__func__));
	}
}
