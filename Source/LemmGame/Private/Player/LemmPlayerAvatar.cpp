#include "Player/LemmPlayerAvatar.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Game/Buffs/LemmBuffComponent.h"
#include "Game/Magic/LemmMagicCastingComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Input/LemmInputConfig.h"
#include "InputMappingContext.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "LemmGame/LemmGameplayTags.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmPlayerAvatar)

FName		 ALemmPlayerAvatar::SpringArmName("CameraBoom");
FName		 ALemmPlayerAvatar::CameraName("GameCam");
FName		 ALemmPlayerAvatar::StaticMeshName("DebugMesh");
FName		 ALemmPlayerAvatar::MagicCastingName("MagicCasting");
FName		 ALemmPlayerAvatar::BuffName("Buffs");

const TCHAR* ALemmPlayerAvatar::DebugMeshRef(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cube.Cube'"));

ALemmPlayerAvatar::ALemmPlayerAvatar()
{
	UCapsuleComponent* SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetCapsuleHalfHeight(48.f);
	SuperCapsule->SetCapsuleRadius(30.f);
	SuperCapsule->ShapeColor = FColor::Purple;
	SuperCapsule->SetLineThickness(2.f);
	SuperCapsule->SetHiddenInGame(false);

	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->bOrientRotationToMovement = true;
	SuperCharacterMovement->MaxFlySpeed = GetDefaultMaxFlySpeed();
	SuperCharacterMovement->BrakingDecelerationFlying = GetDefaultBrakingDecelerationFlying();

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(SpringArmName);
	SpringArmComponent->SetupAttachment(GetRootComponent());
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->TargetArmLength = 219.9475f;
	SpringArmComponent->SocketOffset = ALemmPlayerAvatar::GetStillSocketOffset();

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(CameraName);
	CameraComponent->SetupAttachment(SpringArmComponent, SpringArmComponent->GetAttachSocketName());
	CameraComponent->SetFieldOfView(ALemmPlayerAvatar::GetStillFieldOfView());

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	StaticMeshComponent->SetupAttachment(GetRootComponent());
	if (UStaticMesh* DebugMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(DebugMeshRef).Object; IsValid(DebugMesh) == true)
	{
		StaticMeshComponent->SetStaticMesh(DebugMesh);
		StaticMeshComponent->SetWorldScale3D(FVector(.4f));
	}

	MagicCastingComponent = CreateDefaultSubobject<ULemmMagicCastingComponent>(MagicCastingName);

	BuffComponent = CreateDefaultSubobject<ULemmBuffComponent>(BuffName);

	bUseControllerRotationYaw = false;
}

void ALemmPlayerAvatar::BeginPlay()
{
	Super::BeginPlay();

	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->SetMovementMode(MOVE_Flying);

	MagicCastingComponent->SetOwningPawn(this);
}

void ALemmPlayerAvatar::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Fly speed: %.0f || Decel.: %.0f"), SuperCharacterMovement->MaxFlySpeed, SuperCharacterMovement->BrakingDecelerationFlying), true, true, FLinearColor::Gray, 0.5f, FName(__func__));

	if (bMoveFiring == true)
	{
		CameraComponent->SetFieldOfView(UKismetMathLibrary::FInterpTo(CameraComponent->FieldOfView, GetMovementFieldOfView(), DeltaSeconds, .4f));
		SpringArmComponent->SocketOffset = UKismetMathLibrary::VInterpTo(SpringArmComponent->SocketOffset, GetMovementSocketOffset(), DeltaSeconds, .4f);
	}
	else
	{
		CameraComponent->SetFieldOfView(UKismetMathLibrary::FInterpTo(CameraComponent->FieldOfView, GetStillFieldOfView(), DeltaSeconds, .4f));
		SpringArmComponent->SocketOffset = UKismetMathLibrary::VInterpTo(SpringArmComponent->SocketOffset, GetStillSocketOffset(), DeltaSeconds, .4f);
	}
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
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Move), ETriggerEvent::Canceled, this, &ALemmPlayerAvatar::StopMoveAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Move), ETriggerEvent::Completed, this, &ALemmPlayerAvatar::StopMoveAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Look), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::LookAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Delevate), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::DelevateAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_MagicCast), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::MagicCastAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Hop), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::HopAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Dash), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::DashAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SpeedUp), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::BeginSpeedUpAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SpeedUp), ETriggerEvent::Completed, this, &ALemmPlayerAvatar::EndSpeedUpAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SpeedUp), ETriggerEvent::Canceled, this, &ALemmPlayerAvatar::EndSpeedUpAction);
	}
}

void ALemmPlayerAvatar::MoveAction(const FInputActionValue& InputActionValue)
{
	const FVector2D Vector2DValue = InputActionValue.Get<FVector2D>();
	AddMovementInput(UKismetMathLibrary::Quat_VectorForward(GetControlRotation().Quaternion()), Vector2DValue.X);
	AddMovementInput(UKismetMathLibrary::Quat_VectorRight(GetControlRotation().Quaternion()), Vector2DValue.Y);
	bMoveFiring = true;
}


void ALemmPlayerAvatar::StopMoveAction(const FInputActionValue& InputActionValue)
{
	bMoveFiring = false;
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

void ALemmPlayerAvatar::MagicCastAction(const FInputActionValue& InputActionValue)
{
	MagicCastingComponent->TryCastNextSpell();
}

void ALemmPlayerAvatar::HopAction(const FInputActionValue& InputActionValue)
{
	const FVector	UpVector = GetActorUpVector();
	const FVector	ForwardVector = GetActorForwardVector();
	FVector			Velocity = GetActorLocation();
	constexpr float UpDist(240.f);
	constexpr float ForwardDist(60.f);
	Velocity += UpVector * UpDist + ForwardVector * ForwardDist;
	GetCharacterMovement()->AddImpulse(Velocity, false);
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Hop!")), true, true, FLinearColor(.65f, .7f, 1.f), 3.5f, FName(__func__));
}

void ALemmPlayerAvatar::DashAction(const FInputActionValue& InputActionValue)
{
	const FVector	ForwardVector = GetActorForwardVector();
	constexpr float ForwardDist(320.f);
	FVector			Velocity = GetActorLocation();
	Velocity += ForwardVector * ForwardDist;
	GetCharacterMovement()->AddImpulse(Velocity, false);
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Dash")), true, true, FLinearColor(.7f, .4f, .0f), 3.5f, FName(__func__));
}

void ALemmPlayerAvatar::BeginSpeedUpAction(const FInputActionValue& InputActionValue)
{
	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->MaxWalkSpeed = 250.f;
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Begin Speed Up")), true, true, FLinearColor(.8f, .6f, .8f), 3.5f, FName(__func__));
}

void ALemmPlayerAvatar::EndSpeedUpAction(const FInputActionValue& InputActionValue)
{
	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->MaxWalkSpeed = 190.f;
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Begin Speed Up")), true, true, FLinearColor(.4f, .6f, .4f), 3.5f, FName(__func__));
}
