#include "Game/Dolls/LemmDollBox.h"

#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/Magic/LemmMagicSpellSpades.h"
#include "Kismet/GameplayStatics.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBox)

FName ALemmDollBox::StaticMeshName("Mesh");

ALemmDollBox::ALemmDollBox()
	: OwningPlayerID(0)
	, SpawnOffset(FVector(0.f, 0.f, -25.f))
{
	CharacterClass = ALemmCharacterDoll::StaticClass();

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	SetRootComponent(StaticMeshComponent);
	StaticMeshComponent->SetCollisionObjectType(ECC_GameTraceChannel1);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ALemmDollBox::BeginPlay()
{
	Super::BeginPlay();
}

void ALemmDollBox::RequestNewPawn()
{
	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
	FVector SpawnLocation = GetActorLocation();
	SpawnLocation += SpawnOffset;
	if (AActor* NewPawn = GetWorld()->SpawnActor<AActor>(CharacterClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams); IsValid(NewPawn) == true)
	{
		UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Spawn box received new pawn request!")), true, true, FLinearColor::Green, 3.5f, FName(__func__));
	}
}

void ALemmDollBox::BeginReceiveMagic_Implementation(ULemmMagicSpellBase* Spell)
{
	// if (Spell->IsA(ULemmMagicSpellSpades::StaticClass()) == true)
	// {
		K2_DoOnMagicAffectedBlueprintDecorativeEffect();
		RequestNewPawn();
	// }
}

void ALemmDollBox::EndReceiveMagic_Implementation() {}