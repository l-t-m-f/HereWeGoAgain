#include "Game/Pickups/LemmPickupSpawner.h"

#include "Components/CapsuleComponent.h"
#include "Game/Pickups/LemmPickupBase.h"
#include "Game/Pickups/LemmPickupCard.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

FName ALemmPickupSpawner::CapsuleName("Root");

ALemmPickupSpawner::ALemmPickupSpawner()
	: AreaRadius(4000.f)
{
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(CapsuleName);
	CapsuleComponent->SetCapsuleRadius(48.f);
	CapsuleComponent->SetCapsuleHalfHeight(64.f);
	CapsuleComponent->ShapeColor = FColor::Blue;
	CapsuleComponent->SetLineThickness(2.f);
	CapsuleComponent->SetHiddenInGame(false);
	SetRootComponent(CapsuleComponent);
}

void ALemmPickupSpawner::BeginPlay()
{
	Super::BeginPlay();
	SpawnPickupInArea();
}

void ALemmPickupSpawner::SpawnPickupInArea()
{
	constexpr float						  SpawnTraceLength(4000.f);
	constexpr float						  SpawnTraceDuration(.5f);
	constexpr float						  SpawnTraceRadius(5.f);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = TArray<TEnumAsByte<EObjectTypeQuery>>();
	TArray<AActor*>						  IgnoreList = TArray<AActor*>();
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery1);
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery2);
	FHitResult Hit;
	do
	{
		const FVector2D Point = FMath::RandPointInCircle(AreaRadius);
		FVector			SpawnTraceStart = GetActorLocation();
		SpawnTraceStart.X += Point.X;
		SpawnTraceStart.Y += Point.Y;
		FVector SpawnTraceEnd = SpawnTraceStart + (UKismetMathLibrary::NegateVector(FVector::UpVector) * SpawnTraceLength);
		if (UKismetSystemLibrary::SphereTraceSingleForObjects(this, SpawnTraceStart, SpawnTraceEnd, SpawnTraceRadius, ObjectTypes, false, IgnoreList, EDrawDebugTrace::ForDuration, Hit, true, FLinearColor(1., .8f, 0), FLinearColor(1., 0.f, .4f), SpawnTraceDuration) == true)
		{
			if (Hit.bBlockingHit == true)
			{
				break;
			}
		}
	}
	while (true);
	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	GetWorld()->SpawnActor<ALemmPickupBase>(ALemmPickupCard::StaticClass(), Hit.ImpactPoint + FVector(0.f, 0.f, 200.f), FRotator::ZeroRotator, SpawnParams);
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("New pickup spawned at %s!"), *Hit.ImpactPoint.ToCompactString()));
	// UKismetSystemLibrary::DrawDebugCircle(this, GetActorLocation(), AreaRadius, 12, FLinearColor(1.f, 1.f, 1.f), 2.5f, 5.f, FVector(1, 0, 0), FVector(0, 1, 0));
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(SpawnRoutine, FTimerDelegate().CreateUObject(this, &ALemmPickupSpawner::SpawnPickupInArea), FMath::RandRange(7.f, 9.f), false);
}