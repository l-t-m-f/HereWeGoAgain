#pragma once
#include "GameFramework/Character.h"
#include "InputActionValue.h"

#include "LemmPlayerAvatar.generated.h"

class ULemmBuffComponent;
class ULemmMagicCastingComponent;
class ULemmInputConfig;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ALemmPlayerAvatar : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmMagicCastingComponent> MagicCastingComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmBuffComponent> BuffComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmInputConfig> InputConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	bool bMoveFiring;
	
public:
	ALemmPlayerAvatar();

	static FName					SpringArmName;
	static FName					CameraName;
	static FName					StaticMeshName;
	static FName					MagicCastingName;
	static FName					BuffName;
	static const TCHAR*				DebugMeshRef;

	virtual void					BeginPlay() override;
	virtual void					Tick(float DeltaSeconds) override;
	virtual void					SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void							MoveAction(const FInputActionValue& InputActionValue);
	void							StopMoveAction(const FInputActionValue& InputActionValue);
	void							LookAction(const FInputActionValue& InputActionValue);
	void							DelevateAction(const FInputActionValue& InputActionValue);
	void							MagicCastAction(const FInputActionValue& InputActionValue);
	void							HopAction(const FInputActionValue& InputActionValue);
	void							DashAction(const FInputActionValue& InputActionValue);
	void							BeginSpeedUpAction(const FInputActionValue& InputActionValue);
	void							EndSpeedUpAction(const FInputActionValue& InputActionValue);

	FORCEINLINE ULemmBuffComponent* GetBuffs() const { return BuffComponent; }

private:
	static FORCEINLINE float   GetDefaultMaxFlySpeed() { return 399.3454f; }
	static FORCEINLINE float   GetBuffedMaxFlySpeed() { return 469.2134f; }
	static FORCEINLINE float   GetDefaultBrakingDecelerationFlying() { return 34.9957f; }
	static FORCEINLINE FVector GetStillSocketOffset() { return FVector(0.f, 32.9984f, 49.0014f); }
	static FORCEINLINE FVector GetMovementSocketOffset() { return FVector::ZeroVector; }
	static FORCEINLINE float GetStillFieldOfView() { return 104.9947f; }
	static FORCEINLINE float GetMovementFieldOfView() { return 114.9947f; }
};