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

public:
	ALemmPickupBase();

	static FName SphereName;
	static FName StaticMeshName;

#if WITH_EDITORONLY_DATA
	static FName ArrowName;
#endif

	static const TCHAR* BaseMeshRef;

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
	void BeginInteract_Implementation() override;
	void EndInteract_Implementation() override;

	/* ILemmInteractible ends. */
};