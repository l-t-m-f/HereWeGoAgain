#pragma once
#include "LemmBuffComponent.h"
#include "LemmGame/LemmGameplayTags.h"

#include "LemmBuffRingActor.generated.h"

class UArrowComponent;
class USphereComponent;

UCLASS()
class ALemmBuffRingActor : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<USphereComponent> SphereComponent;

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UArrowComponent> ArrowComponent;
#endif

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FTimerHandle Cooldown;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FTimerHandle BuffDuration;

public:
	ALemmBuffRingActor();

	static FName StaticMeshName;
	static FName SphereName;
#if WITH_EDITORONLY_DATA
	static FName ArrowName;
#endif

	static const TCHAR* BuffRingMeshRef;

	UFUNCTION()
	void				OnInnerSphereBeginOverlap(UPrimitiveComponent* PrimitiveComponent, AActor* Actor, UPrimitiveComponent* PrimitiveComponent1, int I, bool bArg, const FHitResult& HitResult);
	
	void				OnCooldownFinished();

private:
	static FORCEINLINE FLemmSpeedBuff GetDefaultSpeedBuff() { return FLemmSpeedBuff(LemmTags::BuffTag_RingMaxWalkSpeed, 200.f, 3.f); }
};
