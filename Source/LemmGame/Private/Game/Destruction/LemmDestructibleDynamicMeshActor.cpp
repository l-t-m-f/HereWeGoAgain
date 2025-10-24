#include "Game/Destruction/LemmDestructibleDynamicMeshActor.h"

#include "GeometryScript/MeshAssetFunctions.h"
#include "GeometryScript/MeshBasicEditFunctions.h"
#include "GeometryScript/MeshBooleanFunctions.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDestructibleDynamicMeshActor)

const TCHAR* ALemmDestructibleDynamicMeshActor::CarveToolShape(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));

ALemmDestructibleDynamicMeshActor::ALemmDestructibleDynamicMeshActor()
{
	CarveToolMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(CarveToolShape).Object;

	UDynamicMeshComponent* SuperDynamicMeshComponent = Super::GetDynamicMeshComponent();
	SuperDynamicMeshComponent->bEnableComplexCollision = true;
	SuperDynamicMeshComponent->CollisionType = CTF_UseComplexAsSimple;
	SuperDynamicMeshComponent->SetCollisionObjectType(ECC_WorldDynamic);

	StaticToDynamicMeshes = TArray<FLemmStaticMeshToDynamicContainer>();
}

void ALemmDestructibleDynamicMeshActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UDynamicMeshComponent* SuperDynamicMeshComponent = Super::GetDynamicMeshComponent();
	UDynamicMesh*		   DynamicMesh = SuperDynamicMeshComponent->GetDynamicMesh();
	DynamicMesh->Reset();
	TArray<UMaterialInterface*> CombinedMaterials = TArray<UMaterialInterface*>();
	for (const FLemmStaticMeshToDynamicContainer& StoDContainer : StaticToDynamicMeshes)
	{
		if (!StoDContainer.StaticMesh)
		{
			continue;
		}
		UDynamicMesh*			   AppendMesh = AllocateComputeMesh();
		EGeometryScriptOutcomePins CopyMeshResult;
		UGeometryScriptLibrary_StaticMeshFunctions::CopyMeshFromStaticMeshV2(StoDContainer.StaticMesh, AppendMesh, FGeometryScriptCopyMeshFromAssetOptions(), FGeometryScriptMeshReadLOD(), CopyMeshResult);
		if (CopyMeshResult == EGeometryScriptOutcomePins::Failure)
		{
			continue;
		}
		UGeometryScriptLibrary_MeshBasicEditFunctions::AppendMeshWithMaterials(DynamicMesh, CombinedMaterials, AppendMesh, StoDContainer.Materials, CombinedMaterials, StoDContainer.RelativeTransform, false, FGeometryScriptAppendMeshOptions());
		UKismetSystemLibrary::PrintString(this, TEXT("Test"));
	}
	SuperDynamicMeshComponent->ConfigureMaterialSet(CombinedMaterials);
}

void ALemmDestructibleDynamicMeshActor::ApplyDestructionAtLocation_Implementation(FVector Location)
{
	ILemmDestructible::ApplyDestructionAtLocation_Implementation(Location);
	CarveHole(Location);
}

void ALemmDestructibleDynamicMeshActor::CarveHole(const FVector& Location)
{
	UDynamicMeshComponent*	   SuperDynamicMeshComponent = Super::GetDynamicMeshComponent();
	UDynamicMesh*			   DynamicMesh = SuperDynamicMeshComponent->GetDynamicMesh();
	UDynamicMesh*			   ToolMesh = AllocateComputeMesh();
	EGeometryScriptOutcomePins CopyMeshResult;
	UGeometryScriptLibrary_StaticMeshFunctions::CopyMeshFromStaticMeshV2(CarveToolMesh, ToolMesh, FGeometryScriptCopyMeshFromAssetOptions(), FGeometryScriptMeshReadLOD(), CopyMeshResult);
	if (CopyMeshResult == EGeometryScriptOutcomePins::Failure)
	{
		return;
	}
	FTransform ToolTransform = FTransform(Location);
	ToolTransform.SetScale3D(FVector(1.35f));
	UGeometryScriptLibrary_MeshBooleanFunctions::ApplyMeshBoolean(DynamicMesh, FTransform(FVector::ZeroVector), ToolMesh, ToolTransform, EGeometryScriptBooleanOperation::Subtract, FGeometryScriptMeshBooleanOptions());
}