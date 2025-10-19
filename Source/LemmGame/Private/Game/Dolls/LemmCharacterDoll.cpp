#include "Game/Dolls/LemmCharacterDoll.h"

#include "Game/Dolls/LemmDollAIController.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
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
	
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ALemmDollAIController::StaticClass();

	LandedDelegate.AddDynamic(this, &ALemmCharacterDoll::RequestRoamFromControllerBecauseLanded);
	
	
}

void ALemmCharacterDoll::RequestRoamFromControllerBecauseLanded(const FHitResult& Hit)
{
	if (ALemmDollAIController* CustomAIController = GetController<ALemmDollAIController>(); IsValid(CustomAIController))
	{
		CustomAIController->RequestRoam();
		UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("AI possessed character landed and requesting roam!")), true, true, FLinearColor(.42f, .32f, .04f), 3.5f, FName(__func__));
	}
}