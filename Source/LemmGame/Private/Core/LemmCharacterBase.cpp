#include "Core/LemmCharacterBase.h"

#include "AI/LemmAIController.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmCharacterBase)

ALemmCharacterBase::ALemmCharacterBase()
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
	
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ALemmAIController::StaticClass();
	

	LandedDelegate.AddDynamic(this, &ALemmCharacterBase::RequestRoamFromControllerBecauseLanded);
}

void ALemmCharacterBase::RequestRoamFromControllerBecauseLanded(const FHitResult& Hit)
{
	if (ALemmAIController* CustomAIController = GetController<ALemmAIController>(); IsValid(CustomAIController))
	{
		CustomAIController->RequestRoam();
		UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("AI possessed character landed and requesting roam!")), true, true, FLinearColor(.42f, .32f, .04f), 3.5f, FName(__func__));
	}
}