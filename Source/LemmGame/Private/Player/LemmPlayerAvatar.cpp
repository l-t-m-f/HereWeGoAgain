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

FName ALemmPlayerAvatar::SpringArmName("CameraBoom");
FName ALemmPlayerAvatar::CameraName("GameCam");
FName ALemmPlayerAvatar::MagicCastingName("MagicCasting");
FName ALemmPlayerAvatar::BuffName("Buffs");

ALemmPlayerAvatar::ALemmPlayerAvatar()
{
	UCapsuleComponent* SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetCapsuleHalfHeight(39.f);
	SuperCapsule->SetCapsuleRadius(39.f);
	SuperCapsule->ShapeColor = FColor::Cyan;
	SuperCapsule->SetLineThickness(1.2f);
	SuperCapsule->SetHiddenInGame(true);

	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->bOrientRotationToMovement = true;
	SuperCharacterMovement->MaxFlySpeed = GetDefaultMaxFlySpeed();
	SuperCharacterMovement->BrakingDecelerationFlying = GetDefaultBrakingDecelerationFlying();

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(SpringArmName);
	SpringArmComponent->SetupAttachment(GetRootComponent());
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->TargetArmLength = 259.94751f;
	SpringArmComponent->bEnableCameraLag = true;
	SpringArmComponent->bEnableCameraRotationLag = true;
	SpringArmComponent->CameraLagSpeed = 6.f;
	SpringArmComponent->CameraRotationLagSpeed = 12.f;
	SpringArmComponent->SocketOffset = ALemmPlayerAvatar::GetStillSocketOffset();

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(CameraName);
	CameraComponent->SetupAttachment(SpringArmComponent, SpringArmComponent->GetAttachSocketName());
	CameraComponent->SetFieldOfView(ALemmPlayerAvatar::GetStillFieldOfView());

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
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Fly speed: %.0f || Decel.: %.0f || HVel.: %.0f"), SuperCharacterMovement->MaxFlySpeed, SuperCharacterMovement->BrakingDecelerationFlying, FVector(GetVelocity().X, GetVelocity().Y, 0.f).Length()), true, false, FLinearColor::Gray, 0.5f, FName(__func__));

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
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Elevate), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::ElevateAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_PrimaryMagicCast), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::PrimaryMagicCastAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SecondaryMagicCast), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::SecondaryMagicCastAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SecondaryMagicPick), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::SecondaryMagicPickAction);
		// EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Hop), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::HopAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_Dash), ETriggerEvent::Triggered, this, &ALemmPlayerAvatar::DashAction);
		EnhancedPlayerInputComponent->BindAction(InputConfig->FindNativeInputActionForTag(LemmTags::InputTag_SpeedUp), ETriggerEvent::Started, this, &ALemmPlayerAvatar::BeginSpeedUpAction);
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

void ALemmPlayerAvatar::ElevateAction(const FInputActionValue& InputActionValue)
{
	const float FloatValue = InputActionValue.Get<float>();
	// The bellow works faster in Release build for some unholy reason...
	AddActorWorldOffset(UKismetMathLibrary::Quat_VectorUp(GetControlRotation().Quaternion()) * FloatValue, true);
}

void ALemmPlayerAvatar::PrimaryMagicCastAction(const FInputActionValue& InputActionValue)
{
	MagicCastingComponent->TryCastMagic(false);
}

void ALemmPlayerAvatar::SecondaryMagicCastAction(const FInputActionValue& InputActionValue)
{
	OnSecondaryMagicCasted.Broadcast(MagicCastingComponent->GetSecondaryMagicIndex());
	MagicCastingComponent->TryCastMagic(true);
}
void ALemmPlayerAvatar::SecondaryMagicPickAction(const FInputActionValue& InputActionValue)
{
	if (const float FloatValue = InputActionValue.Get<float>(); FloatValue < 0)
	{
		MagicCastingComponent->DecrementSecondaryMagic();
		OnSecondaryMagicPicked.Broadcast(MagicCastingComponent->GetSecondaryMagicIndex());
	}
	else if (FloatValue > 0)
	{
		MagicCastingComponent->IncrementSecondaryMagic();
		OnSecondaryMagicPicked.Broadcast(MagicCastingComponent->GetSecondaryMagicIndex());
	}
}

void ALemmPlayerAvatar::HopAction(const FInputActionValue& InputActionValue)
{
	const FVector	UpVector = GetActorUpVector();
	const FVector	ForwardVector = GetActorForwardVector();
	FVector			Velocity = GetActorLocation();
	constexpr float ForwardDist(60.f);
	Velocity += UpVector * ALemmPlayerAvatar::GetDefaultHopForce() + ForwardVector * ForwardDist;
	GetCharacterMovement()->AddImpulse(Velocity, false);
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Hop!")), true, true, FLinearColor(.65f, .7f, 1.f), 3.5f, FName(__func__));
}

void ALemmPlayerAvatar::DashAction(const FInputActionValue& InputActionValue)
{
	const FVector	UpVector = GetActorUpVector();
	constexpr float UpDist(-120.f);
	const FVector	ForwardVector = GetActorForwardVector();
	FVector			Velocity = GetActorLocation();
	Velocity += UpVector * UpDist + ForwardVector * ALemmPlayerAvatar::GetDefaultDashForce();
	GetCharacterMovement()->AddImpulse(Velocity, false);
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Dash")), true, true, FLinearColor(.7f, .4f, .0f), 3.5f, FName(__func__));
	DoDashBlueprintDecorativeEffect();
}

void ALemmPlayerAvatar::BeginSpeedUpAction(const FInputActionValue& InputActionValue)
{
	ActiveBuff = BuffComponent->ApplySpeedBuff(FLemmSpeedBuff(LemmTags::BuffTag_SpeedUpAction, 155.f, 0.f, 1.f, true));
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Begin Speed Up")), true, true, FLinearColor(.4f, .6f, .4f), 3.5f, FName(__func__));
}

void ALemmPlayerAvatar::EndSpeedUpAction(const FInputActionValue& InputActionValue)
{
	BuffComponent->ClearSpeedBuff(ActiveBuff);
	ActiveBuff = FLemmSpeedBuffHeadFragment();
	UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("End Speed Up")), true, true, FLinearColor(.8f, .6f, .8f), 3.5f, FName(__func__));
}
