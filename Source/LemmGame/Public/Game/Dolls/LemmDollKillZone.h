#pragma once

#include "LemmDollKillZone.generated.h"

class UBoxComponent;

UCLASS()
class ALemmDollKillZone : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<UBoxComponent> BoxComponent;
	
public:
	ALemmDollKillZone();
	
	static FName BoxName;
	
	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
};
