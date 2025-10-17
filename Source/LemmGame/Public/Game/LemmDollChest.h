#pragma once

#include "LemmDollChest.generated.h"

class UBoxComponent;

UCLASS()
class ALemmDollChest : public AActor
{
	
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UBoxComponent> BoxComponent;
	
public:
	ALemmDollChest();
	
	static FName StaticMeshName;
	static FName BoxName;

	static const TCHAR *ChestMeshRef;
	
};
