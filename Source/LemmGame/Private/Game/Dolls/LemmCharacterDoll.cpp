#include "Game/Dolls/LemmCharacterDoll.h"

#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "Game/Dolls/LemmDollAIController.h"
#include "Game/Magic/LemmMagicSpellBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NavigationInvokerComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmCharacterDoll)

FName ALemmCharacterDoll::NavigationInvokerName("NavInvoker");

ALemmCharacterDoll::ALemmCharacterDoll()
	: bRoamingEnabled(false)
	, RoamingDirection(FVector::ZeroVector)
{
	UCapsuleComponent* SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetHiddenInGame(true);
	SuperCapsule->ShapeColor = FColor::Green;
	SuperCapsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);

	USkeletalMeshComponent* SuperSkeleton = Super::GetMesh();
	SuperSkeleton->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

#if WITH_EDITORONLY_DATA
	UArrowComponent* SuperArrow = Super::GetArrowComponent();
	SuperArrow->SetHiddenInGame(false);
#endif

	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->GravityScale = 0.802144f;
	SuperCharacterMovement->bOrientRotationToMovement = true;
	SuperCharacterMovement->bCanWalkOffLedges = true;
	SuperCharacterMovement->MaxWalkSpeed = GetDefaultMaxWalkSpeed();
	SuperCharacterMovement->LedgeCheckThreshold = GetDefaultLedgeCheckThreshold();
	SuperCharacterMovement->SetWalkableFloorAngle(65.f);
	SuperCharacterMovement->RotationRate = FRotator(0.f, 0.f, 279.98575f);
	SuperCharacterMovement->AvoidanceConsiderationRadius = 118.004765f;

	NavigationInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(NavigationInvokerName);

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ALemmDollAIController::StaticClass();
}

void ALemmCharacterDoll::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->SetAvoidanceEnabled(true);
}
void ALemmCharacterDoll::BeginPlay()
{
	Super::BeginPlay();
	GetController<ALemmDollAIController>()->SetCurrentBehavior(ALemmDollAIController::GetDefaultDollBehavior());
}

void ALemmCharacterDoll::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bRoamingEnabled == true)
	{
		AddMovementInput(RoamingDirection, 1.f);
	}
}

void ALemmCharacterDoll::SetRoamingDirection(FVector InValue)
{
	RoamingDirection = InValue;
}
void ALemmCharacterDoll::SetRoamingEnabled(bool bInState)
{
	bRoamingEnabled = bInState;
}

void ALemmCharacterDoll::BeginReceiveMagic_Implementation(ULemmMagicSpellBase* Spell, FVector SpellNormal)
{
	ILemmMagicAffectable::BeginReceiveMagic_Implementation(Spell, SpellNormal);

	Spell->DoSpellEffect(Spell->GetCastSource(), this, SpellNormal);

	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Doll hit with magic!")), true, true, FLinearColor(.44f, .9f, .1f), 3.5f, FName(__func__));
}

void ALemmCharacterDoll::EndReceiveMagic_Implementation()
{
	ILemmMagicAffectable::EndReceiveMagic_Implementation();
}
