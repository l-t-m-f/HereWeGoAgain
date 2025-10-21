#pragma once

#include "LemmDollStaircase.generated.h"

class UArrowComponent;
class UBoxComponent;

UCLASS()
class ALemmDollStaircase : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	int StepCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UBoxComponent> BoxComponent;

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UArrowComponent> ArrowComponent;
#endif

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent;

public:
	ALemmDollStaircase();

	void		 BuildStep();

	static FName BoxName;
	static FName InstancedStaticMeshName;
#if WITH_EDITORONLY_DATA
	static FName ArrowName;
#endif

	static const TCHAR* StaircaseMeshRef;
};