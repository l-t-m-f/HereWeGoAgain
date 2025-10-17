#pragma once
#include "GameFramework/Character.h"
#include "InputActionValue.h"

#include "LemmPlayerAvatar.generated.h"

class ULemmInputConfig;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ALemmPlayerAvatar : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmInputConfig> InputConfig;
	
public:
	ALemmPlayerAvatar();

	static FName SpringArmName;
	static FName CameraName;
	static FName StaticMeshName;
	static const TCHAR * DebugMeshName;

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	void		 MoveAction(const FInputActionValue& InputActionValue);
	void		 LookAction(const FInputActionValue& InputActionValue);
	void		 DelevateAction(const FInputActionValue& InputActionValue);
	
};