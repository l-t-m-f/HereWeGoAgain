#include "LemmDollStaircase.h"

#include "Components/InstancedStaticMeshComponent.h"

FName		 ALemmDollStaircase::InstancedStaticMeshName("StaircaseMeshes");
const TCHAR* ALemmDollStaircase::StaircaseMeshRef(TEXT("/Script/Engine.StaticMesh'/Game/LevelPrototyping/Build/SM_LemmGeneratedStaircaseStep.SM_LemmGeneratedStaircaseStep'"));

ALemmDollStaircase::ALemmDollStaircase() : StepCount(0)
{
	InstancedStaticMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(InstancedStaticMeshName);
	if (UStaticMesh* StaircaseMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(StaircaseMeshRef).Object; IsValid(StaircaseMesh) == true)
	{
		InstancedStaticMeshComponent->SetStaticMesh(StaircaseMesh);
	}
}

void ALemmDollStaircase::BuildStep()
{
	FTransform StepTransform = GetActorTransform();
	StepTransform.SetLocation(FVector(32.f * StepCount, 0.f, 13.f * StepCount));
	InstancedStaticMeshComponent->AddInstance(StepTransform);
	StepCount++;
}