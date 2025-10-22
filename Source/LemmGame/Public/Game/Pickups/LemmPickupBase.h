#pragma once

#include "Game/Interact/LemmInteractible.h"

#include "LemmPickupBase.generated.h"

class UArrowComponent;
class USphereComponent;

UCLASS()
class ALemmPickupBase : public AActor, public ILemmInteractible
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<USphereComponent> SphereComponent;

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<UArrowComponent> ArrowComponent;
#endif

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	bool bRotatePickup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	float RotationRate;

public:
	ALemmPickupBase();

	static FName SphereName;
	static FName StaticMeshName;

#if WITH_EDITORONLY_DATA
	static FName ArrowName;
#endif

	static const TCHAR* BaseMeshRef;

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintImplementableEvent)
	void K2_DoBlueprintDecorativeEffect();

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/* ILemmInteractible begins. */
protected:
	virtual bool CanInteract() const override;

public:
	void TryBeginInteract_Implementation(AActor* InSource) override;
	void TryCancelInteract_Implementation(AActor* InSource) override;

protected:
	void BeginInteract_Implementation(AActor* InSource) override;
	void EndInteract_Implementation(AActor* InSource) override;

	/* ILemmInteractible ends. */

	void SetRotatePickup(bool bInState);
	void SetRotationRate(float InValue);
	
	FORCEINLINE UStaticMeshComponent* GetStaticMeshComponent() const { return StaticMeshComponent; }
};