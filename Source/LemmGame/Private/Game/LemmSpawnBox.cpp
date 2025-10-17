#include "Game/LemmSpawnBox.h"

#include "Kismet/GameplayStatics.h"
#include "Core/LemmCharacterBase.h"

FName ALemmSpawnBox::StaticMeshName("Mesh");

ALemmSpawnBox::ALemmSpawnBox(): OwningPlayerID(0)
	, SpawnOffset(FVector(0.f, 0.f, -25.f))
{
	CharacterClass = ALemmCharacterBase::StaticClass();
	
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	SetRootComponent(StaticMeshComponent);
	StaticMeshComponent->SetCollisionObjectType(ECC_GameTraceChannel1);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ALemmSpawnBox::BeginPlay()
{
	Super::BeginPlay();
}

void ALemmSpawnBox::RequestNewPawn()
{
	FActorSpawnParameters SpawnParams= FActorSpawnParameters();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
	FVector SpawnLocation = GetActorLocation();
	SpawnLocation += SpawnOffset;
	if (AActor* NewPawn = GetWorld()->SpawnActor<AActor>(CharacterClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams); IsValid(NewPawn) == true)
	{
		UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Spawn box received new pawn request!")), true, true, FLinearColor::Green, 3.5f, FName(__func__));
	}
}

void ALemmSpawnBox::BeginReceiveMagic_Implementation(AActor* InSource)
{
	RequestNewPawn();
}

void ALemmSpawnBox::EndReceiveMagic_Implementation()
{
	
}