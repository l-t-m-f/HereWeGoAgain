#include "Game/Dolls/LemmDollChest.h"

#include "Components/BoxComponent.h"
#include "Core/LemmGameStateBase.h"
#include "Core/LemmUtilitiesLibrary.h"
#include "Core/LemmVictoryComponent.h"
#include "Game/Dolls/LemmCharacterDoll.h"

FName ALemmDollChest::StaticMeshName("Root");
FName ALemmDollChest::BoxName("BoxCollider_CollectionArea");

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollChest)

ALemmDollChest::ALemmDollChest()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	SetRootComponent(StaticMeshComponent);

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(BoxName);
	BoxComponent->SetupAttachment(GetRootComponent());
	BoxComponent->SetHiddenInGame(false);
	BoxComponent->ShapeColor = FColor::Orange;
	BoxComponent->SetLineThickness(2.f);
	BoxComponent->SetBoxExtent(FVector(360.f, 176.f, 160.f));
	BoxComponent->SetRelativeLocation(FVector(0.f, 0.f, 255.f));
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ALemmDollChest::OnCollectionAreaBeginOverlap);
}

void ALemmDollChest::OnCollectionAreaBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ALemmCharacterDoll* Doll = Cast<ALemmCharacterDoll>(OtherActor); IsValid(Doll) == true)
	{
		Doll->Destroy();
		const ALemmGameStateBase* ProjectGameState = ULemmUtilitiesLibrary::GetProjectGameState(this);
		ULemmVictoryComponent*	  VictoryComponent = ProjectGameState->GetComponentByClass<ULemmVictoryComponent>();
		VictoryComponent->CollectDoll();
	}
}