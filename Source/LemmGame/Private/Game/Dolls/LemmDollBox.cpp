#include "Game/Dolls/LemmDollBox.h"

#include "Core/LemmGameModeBase.h"
#include "Core/LemmGameStateBase.h"
#include "Core/LemmUtilitiesLibrary.h"
#include "Core/LemmVictoryComponent.h"
#include "Game/Dolls/LemmCharacterDoll.h"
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

	const ALemmGameStateBase*	 ProjectGameState = ULemmUtilitiesLibrary::GetProjectGameState(this);
	const ULemmVictoryComponent* VictoryComponent = ProjectGameState->GetComponentByClass<ULemmVictoryComponent>();
	DollContentCount = VictoryComponent->GetTotalDolls();

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(SpawnRoutine, FTimerDelegate().CreateUObject(this, &ALemmDollBox::RequestNewPawn), 2.5f, true);
}

void ALemmDollBox::RequestNewPawn()
{
	if (bSpawnDisabled == true)
	{
		return;
	}
	if (DollContentCount <= 0)
	{
		return;
	}
	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
	FVector SpawnLocation = GetActorLocation();
	SpawnLocation += SpawnOffset;
	if (const AActor* NewPawn = GetWorld()->SpawnActor<AActor>(CharacterClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams); IsValid(NewPawn) == true)
	{
		UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Spawn box received new pawn request!")), true, true, FLinearColor::Green, 3.5f, FName(__func__));
		DollContentCount--;
	}
	ALemmGameModeBase* ProjectGameMode = ULemmUtilitiesLibrary::GetProjectGameMode(this);
	ProjectGameMode->OnDollSpawned.Broadcast(DollContentCount);
}

void ALemmDollBox::ReenableSpawn()
{
	bSpawnDisabled = false;
}

void ALemmDollBox::BeginReceiveMagic_Implementation(ULemmMagicSpellBase* Spell, FVector SpellNormal)
{
	K2_DoOnMagicAffectedBlueprintDecorativeEffect();
	bSpawnDisabled = true;
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(SpawnRoutine, FTimerDelegate().CreateUObject(this, &ALemmDollBox::ReenableSpawn), 10.f, false);
}

void ALemmDollBox::EndReceiveMagic_Implementation() {}