#include "Game/Pickups/LemmPickupCard.h"

#include "Game/Magic/LemmMagicCastingComponent.h"
#include "Game/Magic/LemmMagicSpellClubs.h"
#include "Game/Magic/LemmMagicSpellDiamonds.h"
#include "Game/Magic/LemmMagicSpellHearts.h"
#include "Game/Magic/LemmMagicSpellSpades.h"

const TCHAR* ALemmPickupCard::CardMeshRef(TEXT("/Script/Engine.StaticMesh'/Game/LevelPrototyping/Pickups/SM_LemmCardPickup.SM_LemmCardPickup'"));

ALemmPickupCard::ALemmPickupCard()
{
	UStaticMeshComponent* SuperStaticMeshComponent = Super::GetStaticMeshComponent();
	SuperStaticMeshComponent->SetWorldScale3D(FVector(1.f));
	if (UStaticMesh* CardMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(CardMeshRef).Object; IsValid(CardMesh) == true)
	{
		SuperStaticMeshComponent->SetStaticMesh(CardMesh);
	}
	SuperStaticMeshComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
	SetRotatePickup(true);
}

void ALemmPickupCard::BeginPlay()
{
	Super::BeginPlay();
	SetRandomSuit();
}

void ALemmPickupCard::BeginInteract_Implementation(AActor* InSource)
{
	Super::BeginInteract_Implementation(InSource);
	ULemmMagicCastingComponent* SourceMagicCastingComponent = InSource->GetComponentByClass<ULemmMagicCastingComponent>();
	SourceMagicCastingComponent->SetNextSpellMagic(GrantedSpell);
}

void ALemmPickupCard::SetRandomSuit()
{
	TSubclassOf<ULemmMagicSpellBase> RandomSpellPick;
	if (const float RandomValue = FMath::RandRange(0.f, 100.f); RandomValue < 25.f)
	{
		RandomSpellPick = ULemmMagicSpellClubs::StaticClass();
	}
	else if (RandomValue < 50.f)
	{
		RandomSpellPick = ULemmMagicSpellDiamonds::StaticClass();
	}
	else if (RandomValue < 75.f)
	{
		RandomSpellPick = ULemmMagicSpellHearts::StaticClass();
	}
	else
	{
		RandomSpellPick = ULemmMagicSpellSpades::StaticClass();
	}
	GrantedSpell = RandomSpellPick;
}