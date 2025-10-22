#pragma once

#include "DynamicMeshActor.h"
#include "LemmDestructible.h"

#include "LemmDestructibleDynamicMeshActor.generated.h"

USTRUCT(BlueprintType)
struct FLemmStaticMeshToDynamicContainer
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMesh> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UMaterialInterface*> Materials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform RelativeTransform;

	FLemmStaticMeshToDynamicContainer()
		: RelativeTransform(FTransform())
	{
		StaticMesh = nullptr;
		Materials = TArray<UMaterialInterface*>();
	}
};

UCLASS(Blueprintable)
class ALemmDestructibleDynamicMeshActor : public ADynamicMeshActor, public ILemmDestructible
{

	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TArray<FLemmStaticMeshToDynamicContainer> StaticToDynamicMeshes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMesh> CarveToolMesh;

public:
	ALemmDestructibleDynamicMeshActor();

	static const TCHAR* CarveToolShape;

	virtual void		OnConstruction(const FTransform& Transform) override;

	/* ILemmDestructible begins. */
	virtual void ApplyDestructionAtLocation_Implementation(FVector Location) override;
	/* ILemmDestructible ends. */

private:
	void CarveHole(const FVector& Location);
};
