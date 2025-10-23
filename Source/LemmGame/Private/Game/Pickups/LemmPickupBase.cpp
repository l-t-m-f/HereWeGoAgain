#include "Game/Pickups/LemmPickupBase.h"

#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/LemmPlayerAvatar.h"

FName ALemmPickupBase::SphereName("Root");
FName ALemmPickupBase::StaticMeshName("Mesh");

#if WITH_EDITORONLY_DATA
FName ALemmPickupBase::ArrowName("EditorArrow");
#endif

const TCHAR* ALemmPickupBase::BaseMeshRef(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmPickupBase)

ALemmPickupBase::ALemmPickupBase()
	: bRotatePickup(false)
	, RotationRate(0.f)
{
	PrimaryActorTick.bCanEverTick = true;

	constexpr float DefaultLineThickness(2.f);
	constexpr float DefaultSphereRadius(32.f);
	SphereComponent = CreateDefaultSubobject<USphereComponent>(SphereName);
	SetRootComponent(SphereComponent);
	SphereComponent->ShapeColor = FColor(122, 122, 255);
	SphereComponent->SetLineThickness(DefaultLineThickness);
	SphereComponent->SetHiddenInGame(false);
	SphereComponent->SetSphereRadius(DefaultSphereRadius);
	SphereComponent->SetCollisionObjectType(ECC_WorldDynamic);
	SphereComponent->SetCollisionResponseToAllChannels(ECR_Block);
	SphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

#if WITH_EDITORONLY_DATA
	constexpr float DefaultArrowLength(80.f);
	constexpr float DefaultArrowSize(.75f);
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(ArrowName);
	ArrowComponent->SetupAttachment(GetRootComponent());
	ArrowComponent->SetTreatAsASprite(false);
	ArrowComponent->ArrowColor = FColor(0, 212, 255);
	ArrowComponent->ArrowLength = DefaultArrowLength;
	ArrowComponent->ArrowSize = DefaultArrowSize;
	ArrowComponent->SetHiddenInGame(false);
#endif

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	StaticMeshComponent->SetupAttachment(GetRootComponent());
	if (UStaticMesh* Sphere = ConstructorHelpers::FObjectFinder<UStaticMesh>(BaseMeshRef).Object; IsValid(Sphere) == true)
	{
		constexpr float DefaultSphereScale3D(.5f);
		StaticMeshComponent->SetStaticMesh(Sphere);
		StaticMeshComponent->SetWorldScale3D(FVector(DefaultSphereScale3D));
	}

	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ALemmPickupBase::OnSphereBeginOverlap);
}

void ALemmPickupBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bRotatePickup == true)
	{
		StaticMeshComponent->AddRelativeRotation(FRotator(0.f, RotationRate, 0.f));
	}
}
void ALemmPickupBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IsValid(Cast<ALemmPlayerAvatar>(OtherActor)) == true)
	{
		Execute_TryBeginInteract(this, OtherActor);
	}
}

bool ALemmPickupBase::CanInteract() const
{
	return true;
}

void ALemmPickupBase::TryBeginInteract_Implementation(AActor* InSource)
{
	if (CanInteract() == true)
	{
		Execute_BeginInteract(this, InSource);
		Execute_EndInteract(this, InSource);
		K2_DoBlueprintDecorativeEffect();
	}
}

void ALemmPickupBase::TryCancelInteract_Implementation(AActor* InSource)
{
	ILemmInteractible::TryCancelInteract_Implementation(InSource);
}

void ALemmPickupBase::BeginInteract_Implementation(AActor* InSource)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Collected pickup!")), true, true, FLinearColor(.5f, .66f, .66f), 3.5f, FName(__func__));
}

void ALemmPickupBase::EndInteract_Implementation(AActor* InSource)
{
	Destroy();
}

void ALemmPickupBase::SetRotatePickup(const bool bInState)
{
	bRotatePickup = bInState;
}

void ALemmPickupBase::SetRotationRate(float InValue)
{
	RotationRate = InValue;
}
