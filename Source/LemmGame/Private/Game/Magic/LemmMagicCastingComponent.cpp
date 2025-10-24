#include "Game/Magic/LemmMagicCastingComponent.h"

#include "Game/Magic/LemmMagicAffectable.h"
#include "Game/Magic/LemmMagicSpellSecondaryBlankCard.h"
#include "Game/Magic/LemmMagicSpellSecondaryClubsCard.h"
#include "Game/Magic/LemmMagicSpellSecondaryDiamondsCard.h"
#include "Game/Magic/LemmMagicSpellSecondaryHeartsCard.h"
#include "Game/Magic/LemmMagicSpellSecondarySpadesCard.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicCastingComponent)

TArray<TSubclassOf<ULemmMagicSpellBase>> ULemmMagicCastingComponent::SpellBar({
	ULemmMagicSpellSecondaryBlankCard::StaticClass(),
	ULemmMagicSpellSecondaryClubsCard::StaticClass(),
	ULemmMagicSpellSecondaryDiamondsCard::StaticClass(),
	ULemmMagicSpellSecondaryHeartsCard::StaticClass(),
	ULemmMagicSpellSecondarySpadesCard::StaticClass(),
});

ULemmMagicCastingComponent::ULemmMagicCastingComponent()
	: SecondaryMagic(0)
{
	HeldCards.Add(true);
	HeldCards.Add(false);
	HeldCards.Add(false);
	HeldCards.Add(false);
	HeldCards.Add(false);
}

void ULemmMagicCastingComponent::TryCastMagic(const bool bSecondary)
{
	if (CanCastMagic(bSecondary) == true)
	{
		K2_DoCastMagicBlueprintDecorativeEffect(bSecondary ? GetSecondaryMagic() : GetPrimaryMagic());
		if (SecondaryMagic > 0)
		{
			HeldCards[SecondaryMagic] = false;
		}
	}
}

void ULemmMagicCastingComponent::IncrementSecondaryMagic()
{
	SecondaryMagic--;
	SecondaryMagic = FMath::WrapExclusive(SecondaryMagic, 0, 5);
}

void ULemmMagicCastingComponent::DecrementSecondaryMagic()
{
	SecondaryMagic++;
	SecondaryMagic = FMath::WrapExclusive(SecondaryMagic, 0, 5);
}

int32 ULemmMagicCastingComponent::GetSecondaryMagicIndex() const
{
	return SecondaryMagic;	
}

void ULemmMagicCastingComponent::GainCard(int32 CardID)
{
	HeldCards[CardID] = true;
}

void ULemmMagicCastingComponent::UseCard(int32 CardID)
{
	HeldCards[CardID] = false;
}

void ULemmMagicCastingComponent::SetOwningPawn(APawn* InPawn)
{
	OwningPawn = InPawn;
}

bool ULemmMagicCastingComponent::CanCastMagic(const bool bSecondary) const
{
	if (bSecondary == true)
	{
		if (HeldCards[SecondaryMagic] == true)
		{
			return true;
		}
		return false;
	}
	return true;
}

void ULemmMagicCastingComponent::CastMagic(TSubclassOf<ULemmMagicSpellBase> SpellClass)
{
	ULemmMagicSpellBase*				  Spell = NewObject<ULemmMagicSpellBase>(this, SpellClass);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = TArray<TEnumAsByte<EObjectTypeQuery>>();
	TArray<AActor*>						  IgnoreList = TArray<AActor*>();
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery3);
	const FVector ForwardVector = UKismetMathLibrary::Quat_VectorForward(OwningPawn->GetControlRotation().Quaternion());
	const FVector Front = ForwardVector * Spell->GetSpellCastDistance();
	SpellStart = OwningPawn->GetActorLocation() + Front;
	SpellEnd = SpellStart + ForwardVector * Spell->GetSpellRange() + FVector(0.f, 0.f, Spell->GetSpellCastHeight());

	if (TArray<FHitResult> Hits; UKismetSystemLibrary::SphereTraceMultiForObjects(this, SpellStart, SpellEnd, 100.f, ObjectTypes, false, IgnoreList, EDrawDebugTrace::ForDuration, Hits, true, FLinearColor(.1f, .4f, .4f), FLinearColor(1.f, .5f, .5f), .5f) == true)
	{
		for (const FHitResult& Hit : Hits)
		{
			if (Hit.GetActor()->Implements<ULemmMagicAffectable>() == false)
			{
				continue;
			}
			ILemmMagicAffectable::Execute_BeginReceiveMagic(Hit.GetActor(), Spell, Hit.ImpactNormal);
		}
		UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Magic connected!")), true, true, FLinearColor(.15f, 1.f, .4f), 3.5f, FName(__func__));
	}
}
