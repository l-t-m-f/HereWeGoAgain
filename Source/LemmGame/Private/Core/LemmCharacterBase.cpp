#include "Core/LemmCharacterBase.h"

#include "AI/LemmAIController.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmCharacterBase)

FName ALemmCharacterBase::StateTreeName("StateTree");

ALemmCharacterBase::ALemmCharacterBase()
{
	UCapsuleComponent *SuperCapsule = Super::GetCapsuleComponent();
	SuperCapsule->SetHiddenInGame(false);
	SuperCapsule->ShapeColor = FColor::Green;
	SuperCapsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);

	USkeletalMeshComponent *SuperSkeleton = Super::GetMesh();
	SuperSkeleton->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

	UArrowComponent *SuperArrow = Super::GetArrowComponent();
	SuperArrow->SetHiddenInGame(false);

	UCharacterMovementComponent *SuperCharacterMovement = Super::GetCharacterMovement();
	SuperCharacterMovement->bConstrainToPlane = true;
	SuperCharacterMovement->SetPlaneConstraintNormal(FVector(1.f, 0.f, 0.f));

	StateTreeComponent = CreateDefaultSubobject<UStateTreeComponent>(StateTreeName);
	
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ALemmAIController::StaticClass();
}