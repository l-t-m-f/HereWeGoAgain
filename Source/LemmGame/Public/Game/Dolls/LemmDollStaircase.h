#pragma once

#include "LemmDollStaircase.generated.h"

UCLASS()
class ALemmDollStaircase : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	int StepCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent;
	
public:
	ALemmDollStaircase();

	void BuildStep();

	static FName InstancedStaticMeshName;
	static const TCHAR *StaircaseMeshRef;
};