#include "Game/Dolls/LemmDollKillZone.h"

#include "Components/BoxComponent.h"
#include "Core/LemmGameStateBase.h"
#include "Core/LemmUtilitiesLibrary.h"
#include "Game/Dolls/LemmCharacterDoll.h"

FName ALemmDollKillZone::BoxName("Root");

ALemmDollKillZone::ALemmDollKillZone()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(BoxName);
	BoxComponent->SetBoxExtent(FVector(200.f, 200.f, 200.f));
	BoxComponent->ShapeColor = FColor::Red;
	BoxComponent->SetLineThickness(3.5f);
	BoxComponent->SetHiddenInGame(true);
	SetRootComponent(BoxComponent);

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ALemmDollKillZone::OnBoxBeginOverlap);
}

void ALemmDollKillZone::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IsValid(Cast<ALemmCharacterDoll>(OtherActor)) == true)
	{
		OtherActor->Destroy();
		ALemmGameStateBase* ProjectGameState = ULemmUtilitiesLibrary::GetProjectGameState(this);
		ProjectGameState->LoseDoll();
	}
}