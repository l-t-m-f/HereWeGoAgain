#include "Game/Dolls/LemmCharacterDoll.h"

#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "Game/Dolls/LemmDollAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmCharacterDoll)

ALemmCharacterDoll::ALemmCharacterDoll()
{
	UCapsuleComponent* SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetHiddenInGame(false);
	SuperCapsule->ShapeColor = FColor::Green;
	SuperCapsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);

	USkeletalMeshComponent* SuperSkeleton = Super::GetMesh();
	SuperSkeleton->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

	UArrowComponent* SuperArrow = Super::GetArrowComponent();
	SuperArrow->SetHiddenInGame(false);

	UCharacterMovementComponent* SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->bOrientRotationToMovement = true;
	SuperCharacterMovement->bCanWalkOffLedges = true;
	SuperCharacterMovement->MaxWalkSpeed = GetDefaultMaxWalkSpeed();
	SuperCharacterMovement->LedgeCheckThreshold = GetDefaultLedgeCheckThreshold();
	SuperCharacterMovement->SetWalkableFloorAngle(65.f);

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ALemmDollAIController::StaticClass();
}
void ALemmCharacterDoll::BeginPlay()
{
	Super::BeginPlay();
	GetController<ALemmDollAIController>()->SetCurrentBehavior(ALemmDollAIController::GetDefaultDollBehavior());
}
