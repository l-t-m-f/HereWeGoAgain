#include "Game/LemmDestructibleMeshActor.h"

#include "GeometryScript/MeshAssetFunctions.h"
#include "GeometryScript/MeshBasicEditFunctions.h"
#include "GeometryScript/MeshBooleanFunctions.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDestructibleMeshActor)

const TCHAR* ALemmDestructibleMeshActor::CarveToolShape(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));

ALemmDestructibleMeshActor::ALemmDestructibleMeshActor()
{
	CarveToolMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(CarveToolShape).Object;
}

void ALemmDestructibleMeshActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	UDynamicMeshComponent*	   SuperDynamicMeshComponent = Super::GetDynamicMeshComponent();
	UDynamicMesh*			   DynamicMesh = SuperDynamicMeshComponent->GetDynamicMesh();
	UDynamicMesh*			   AppendMesh = AllocateComputeMesh();
	EGeometryScriptOutcomePins CopyMeshResult;
	UGeometryScriptLibrary_StaticMeshFunctions::CopyMeshFromStaticMeshV2(BaseStaticMesh, AppendMesh, FGeometryScriptCopyMeshFromAssetOptions(), FGeometryScriptMeshReadLOD(), CopyMeshResult);
	if (CopyMeshResult == EGeometryScriptOutcomePins::Failure)
	{
		return;
	}
	UGeometryScriptLibrary_MeshBasicEditFunctions::AppendMesh(DynamicMesh, AppendMesh, FTransform(), false, FGeometryScriptAppendMeshOptions());
}

void ALemmDestructibleMeshActor::CarveHole(const FVector& Location)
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
	UGeometryScriptLibrary_MeshBooleanFunctions::ApplyMeshBoolean(DynamicMesh, FTransform(Location), ToolMesh, FTransform::Identity, EGeometryScriptBooleanOperation::Subtract, FGeometryScriptMeshBooleanOptions());
}