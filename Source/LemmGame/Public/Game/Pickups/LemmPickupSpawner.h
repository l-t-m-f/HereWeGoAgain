#pragma once

#include "LemmPickupSpawner.generated.h"

class UCapsuleComponent;

UCLASS()
class ALemmPickupSpawner : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UCapsuleComponent> CapsuleComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	float AreaRadius;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	FTimerHandle SpawnRoutine;
	
public:
	ALemmPickupSpawner();

	static FName CapsuleName;

	virtual void BeginPlay() override;
	
	void SpawnPickupInArea();
	
};
