#include "Game/Dolls/LemmDollChest.h"

#include "Components/BoxComponent.h"

FName ALemmDollChest::StaticMeshName("ChestMesh");
FName ALemmDollChest::BoxName("BoxCollider_CollectionArea");

const TCHAR *ALemmDollChest::ChestMeshRef(TEXT("/Script/Engine.StaticMesh'/Game/LevelPrototyping/DollChest/SM_LemmDollChest.SM_LemmDollChest'"));

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollChest)

ALemmDollChest::ALemmDollChest()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	SetRootComponent(StaticMeshComponent);
	if (UStaticMesh* ChestMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(ChestMeshRef).Object; IsValid(ChestMesh) == true)
	{
		StaticMeshComponent->SetStaticMesh(ChestMesh);
		StaticMeshComponent->SetWorldScale3D(FVector(2.5f));
	}
	
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(BoxName);
	BoxComponent->SetupAttachment(GetRootComponent());
}