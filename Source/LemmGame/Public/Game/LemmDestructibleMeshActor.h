#pragma once
#include "DynamicMeshActor.h"

#include "LemmDestructibleMeshActor.generated.h"

USTRUCT(BlueprintType)
struct FLemmStaticMeshToDynamicContainer
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMesh> StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UMaterialInterface*> Materials;
	
	FLemmStaticMeshToDynamicContainer()
	{
		StaticMesh = nullptr;
		Materials = TArray<UMaterialInterface *>();
	}
};

UCLASS(Blueprintable)
class ALemmDestructibleMeshActor : public ADynamicMeshActor
{

	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TArray<FLemmStaticMeshToDynamicContainer> StaticToDynamicMeshes;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMesh> CarveToolMesh;

public:
	ALemmDestructibleMeshActor();

	static const TCHAR* CarveToolShape;

	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintCallable)
	void CarveHole(const FVector& Location);
};
