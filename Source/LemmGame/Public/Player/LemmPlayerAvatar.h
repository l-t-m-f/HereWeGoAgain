#pragma once

#include "Game/Buffs/LemmBuffComponent.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"

#include "LemmPlayerAvatar.generated.h"

class ULemmMagicCastingComponent;
class ULemmInputConfig;
class UCameraComponent;
class USpringArmComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSecondaryMagicCasted, int32, Card);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSecondaryMagicPicked, int32, Card);

UCLASS()
class ALemmPlayerAvatar : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmMagicCastingComponent> MagicCastingComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmBuffComponent> BuffComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmInputConfig> InputConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool bMoveFiring;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FLemmSpeedBuffHeadFragment ActiveBuff;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnSecondaryMagicCasted OnSecondaryMagicCasted;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true))
	FOnSecondaryMagicPicked OnSecondaryMagicPicked;

public:
	ALemmPlayerAvatar();

	static FName SpringArmName;
	static FName CameraName;
	static FName MagicCastingName;
	static FName BuffName;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void		 MoveAction(const FInputActionValue& InputActionValue);
	void		 StopMoveAction(const FInputActionValue& InputActionValue);
	void		 LookAction(const FInputActionValue& InputActionValue);
	void		 ElevateAction(const FInputActionValue& InputActionValue);
	void		 PrimaryMagicCastAction(const FInputActionValue& InputActionValue);
	void		 SecondaryMagicCastAction(const FInputActionValue& InputActionValue);
	void		 SecondaryMagicPickAction(const FInputActionValue& InputActionValue);
	void		 HopAction(const FInputActionValue& InputActionValue);
	void		 DashAction(const FInputActionValue& InputActionValue);
	void		 BeginSpeedUpAction(const FInputActionValue& InputActionValue);
	void		 EndSpeedUpAction(const FInputActionValue& InputActionValue);

	UFUNCTION(BlueprintImplementableEvent)
	void							DoDashBlueprintDecorativeEffect();

	FORCEINLINE ULemmBuffComponent* GetBuffs() const { return BuffComponent; }

private:
	static FORCEINLINE float   GetDefaultMaxFlySpeed() { return 599.3454f; }
	static FORCEINLINE float   GetBuffedMaxFlySpeed() { return 869.2134f; }
	static FORCEINLINE float   GetDefaultBrakingDecelerationFlying() { return 114.9957f; }
	static FORCEINLINE FVector GetStillSocketOffset() { return FVector(0.f, 32.9984f, 49.0014f); }
	static FORCEINLINE FVector GetMovementSocketOffset() { return FVector::ZeroVector; }
	static FORCEINLINE float   GetStillFieldOfView() { return 104.9947f; }
	static FORCEINLINE float   GetMovementFieldOfView() { return 114.9947f; }
	static FORCEINLINE float   GetDefaultHopForce() { return 59999.9738f; }
	static FORCEINLINE float   GetDefaultDashForce() { return 60000.0024f; }
};