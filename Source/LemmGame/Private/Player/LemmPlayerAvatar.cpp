#include "Player/LemmPlayerAvatar.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Input/LemmInputConfig.h"
#include "InputMappingContext.h"
#include "Kismet/KismetMathLibrary.h"
#include "LemmGame/LemmGameplayTags.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmPlayerAvatar)

FName ALemmPlayerAvatar::SpringArmName("CameraBoom");
FName ALemmPlayerAvatar::CameraName("GameCam");
FName ALemmPlayerAvatar::StaticMeshName("DebugMesh");

const TCHAR * ALemmPlayerAvatar::DebugMeshName(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cube.Cube'"));

ALemmPlayerAvatar::ALemmPlayerAvatar()
{
	UCapsuleComponent *SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetCapsuleHalfHeight(48.f);
	SuperCapsule->SetCapsuleRadius(30.f);
	SuperCapsule->ShapeColor = FColor::Purple;
	SuperCapsule->SetLineThickness(2.f);
	SuperCapsule->SetHiddenInGame(false);
	
	UCharacterMovementComponent *SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->bOrientRotationToMovement = true;
	
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(SpringArmName);
	SpringArmComponent->SetupAttachment(GetRootComponent());
	SpringArmComponent->bUsePawnControlRotation = true;
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(CameraName);
	CameraComponent->SetupAttachment(SpringArmComponent, SpringArmComponent->GetAttachSocketName());

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	StaticMeshComponent->SetupAttachment(GetRootComponent());
	if (UStaticMesh* DebugMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(DebugMeshName).Object; IsValid(DebugMesh) == true)
	{
		StaticMeshComponent->SetStaticMesh(DebugMesh);
		StaticMeshComponent->SetWorldScale3D(FVector(.4f));
	}

	bUseControllerRotationYaw = false;
}

void ALemmPlayerAvatar::BeginPlay()
{
	Super::BeginPlay();
	
	UCharacterMovementComponent *SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->SetMovementMode(MOVE_Flying);
}

void ALemmPlayerAvatar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedPlayerInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent); IsValid(EnhancedPlayerInputComponent) == true)
	{
		if (IsValid(InputConfig) == false)
		{
			return;
		}
		if (IsValid(InputConfig->GetGameControls()) == false)
		{
			return;
		}
		UEnhancedInputLocalPlayerSubsystem* EnhancedInputSubsystem = GetController<APlayerController>()->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		if (IsValid(EnhancedInputSubsystem) == false)
		{
			return;
		}
		EnhancedInputSubsystem->AddMappingContext(InputConfig->GetGameControls(), 0);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Move), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::MoveAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Look), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::LookAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Delevate), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::DelevateAction);
	}
}

void ALemmPlayerAvatar::MoveAction(const FInputActionValue& InputActionValue)
{
	const FVector2D Vector2DValue = InputActionValue.Get<FVector2D>();
	AddMovementInput(UKismetMathLibrary::Quat_VectorForward(GetControlRotation().Quaternion()), Vector2DValue.X);
	AddMovementInput(UKismetMathLibrary::Quat_VectorRight(GetControlRotation().Quaternion()), Vector2DValue.Y);
}

void ALemmPlayerAvatar::LookAction(const FInputActionValue& InputActionValue)
{
	const FVector2D Vector2DValue = InputActionValue.Get<FVector2D>();
	AddControllerYawInput(Vector2DValue.X);
	AddControllerPitchInput(Vector2DValue.Y);
}

void ALemmPlayerAvatar::DelevateAction(const FInputActionValue& InputActionValue)
{
	AddMovementInput(GetActorUpVector(), -1.f);
}
