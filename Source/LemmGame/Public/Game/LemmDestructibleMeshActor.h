#pragma once

#include "GeometryActors/GeneratedDynamicMeshActor.h"

#include "LemmDestructibleMeshActor.generated.h"

UCLASS(Blueprintable)
class ALemmDestructibleMeshActor : public AGeneratedDynamicMeshActor
{

	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMesh> BaseStaticMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMesh> CarveToolMesh;

public:
	ALemmDestructibleMeshActor();

	static const TCHAR* CarveToolShape;

	virtual void RebuildGeneratedMesh(UDynamicMesh* TargetMesh) override;
	
	UFUNCTION(BlueprintCallable)
	void CarveHole(const FVector& Location);
};
