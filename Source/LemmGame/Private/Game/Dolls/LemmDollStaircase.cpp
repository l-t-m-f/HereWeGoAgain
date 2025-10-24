#include "Game/Dolls/LemmDollStaircase.h"

#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"

FName ALemmDollStaircase::BoxName("Root");
FName ALemmDollStaircase::InstancedStaticMeshName("StaircaseMeshes");
#if WITH_EDITORONLY_DATA
FName ALemmDollStaircase::ArrowName("EditorArrow");
#endif

const TCHAR* ALemmDollStaircase::StaircaseMeshRef(TEXT("/Script/Engine.StaticMesh'/Game/LevelPrototyping/Build/SM_LemmGeneratedStaircaseStep.SM_LemmGeneratedStaircaseStep'"));

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollStaircase)

ALemmDollStaircase::ALemmDollStaircase()
	: StepCount(0)
{
	constexpr float DefaultBoxLineThickness(2.5f);
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(BoxName);
	SetRootComponent(BoxComponent);
	BoxComponent->SetBoxExtent(FVector(32.f, 32.f, 48.f));
	BoxComponent->ShapeColor = FColor(170, 125, 110);
	BoxComponent->SetLineThickness(DefaultBoxLineThickness);
	BoxComponent->SetHiddenInGame(false);

#if WITH_EDITORONLY_DATA
	constexpr float DefaultArrowLength(110.f);
	constexpr float DefaultArrowSize(1.f);
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(ArrowName);
	ArrowComponent->SetupAttachment(GetRootComponent());
	ArrowComponent->SetTreatAsASprite(false);
	ArrowComponent->ArrowColor = FColor(222, 150, 252);
	ArrowComponent->ArrowLength = DefaultArrowLength;
	ArrowComponent->ArrowSize = DefaultArrowSize;
	ArrowComponent->SetHiddenInGame(false);
#endif

	InstancedStaticMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(InstancedStaticMeshName);
	if (UStaticMesh* StaircaseMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(StaircaseMeshRef).Object; IsValid(StaircaseMesh) == true)
	{
		InstancedStaticMeshComponent->SetStaticMesh(StaircaseMesh);
	}
	InstancedStaticMeshComponent->SetupAttachment(GetRootComponent());
}

bool ALemmDollStaircase::BuildStep()
{
	FTransform StepTransform = FTransform(FVector(32.f * StepCount, 0.f, 13.f * StepCount) + FVector(0.f, 0.f, -88.f));
	StepTransform.SetRotation(FRotator(0.f, 90.f, 0.f).Quaternion());
	InstancedStaticMeshComponent->AddInstance(StepTransform);
	StepCount++;
	if (StepCount > 40)
	{
		return false;
	}
	return true;
}

void ALemmDollStaircase::ApplyDestructionAtLocation_Implementation(FVector Location)
{
	ILemmDestructible::ApplyDestructionAtLocation_Implementation(Location);
	TArray<int32> Instances = InstancedStaticMeshComponent->GetInstancesOverlappingSphere(Location, 150.f);
	InstancedStaticMeshComponent->RemoveInstances(Instances);
}