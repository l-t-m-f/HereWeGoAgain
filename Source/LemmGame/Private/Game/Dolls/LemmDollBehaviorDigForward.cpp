#include "Game/Dolls/LemmDollBehaviorDigForward.h"

#include "Components/CapsuleComponent.h"
#include "Game/Destruction/LemmDestructibleDynamicMeshActor.h"
#include "Game/Dolls/LemmCharacterDoll.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorDigForward)

ULemmDollBehaviorDigForward::ULemmDollBehaviorDigForward()
{
	SetTaskExecutionFrequency(1.f);
}

void ULemmDollBehaviorDigForward::UnregisterBehavior()
{
	GetOwningDoll()->SetRoamingEnabled(false);
	GetOwningDoll()->SetRoamingDirection(FVector::ZeroVector);
	GetOwningDoll()->GetCharacterMovement()->MaxWalkSpeed = ALemmCharacterDoll::GetDefaultMaxWalkSpeed();
	Super::UnregisterBehavior();
}

void ULemmDollBehaviorDigForward::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
	GetOwningDoll()->SetRoamingEnabled(true);
}

void ULemmDollBehaviorDigForward::ExecuteBehavior()
{
	Super::ExecuteBehavior();
	const FVector	OwnerFront = GetOwningDoll()->GetActorForwardVector();
	GetOwningDoll()->SetRoamingDirection(OwnerFront);
	GetOwningDoll()->GetCharacterMovement()->MaxWalkSpeed = 15.f;
}

void ULemmDollBehaviorDigForward::BehaviorTasks()
{
	constexpr float			 DigDistance(75.f);
	constexpr float			 DigPreviewTime(.8f);
	constexpr float			 PreviewTraceThickness(2.f);
	const UCapsuleComponent* OwningDollCapsule = GetOwningDoll()->GetCapsuleComponent();
	const FVector			 OwningDollForwardVector = GetOwningDoll()->GetActorForwardVector();

	TraceStart = GetOwningDoll()->GetActorLocation();
	TraceStart.Z -= OwningDollCapsule->GetScaledCapsuleHalfHeight();
	TraceEnd = TraceStart + OwningDollForwardVector * DigDistance;
	DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor(225, 195, 25), false, DigPreviewTime, false, PreviewTraceThickness);

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	FTimerDelegate SpellDelegate = FTimerDelegate();
	SpellDelegate.BindUObject(this, &ULemmDollBehaviorDigForward::TryConnectDig);
	TimerManager.SetTimer(DigTask, SpellDelegate, DigPreviewTime, false);
}

void ULemmDollBehaviorDigForward::TryConnectDig()
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = TArray<TEnumAsByte<EObjectTypeQuery>>();
	TArray<AActor*>						  IgnoreList = TArray<AActor*>();
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery1);
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery2);
	constexpr float ConnectTraceThickness(4.f);
	constexpr float ConnectTraceDuration(.33f);
	FHitResult		Hit;
	if (UKismetSystemLibrary::SphereTraceSingleForObjects(this, TraceStart, TraceEnd, 30.f, ObjectTypes, false, IgnoreList, EDrawDebugTrace::ForDuration, Hit, true, FLinearColor(0, .4f, 0), FLinearColor(0, .7f, .1f), ConnectTraceDuration) == true)
	{
		if (Hit.GetActor()->Implements<ULemmDestructible>() == true)
		{
			const FVector RelativeHit = Hit.GetActor()->GetActorTransform().InverseTransformPosition(Hit.ImpactPoint);
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("ImpactPoint: %s"), *Hit.ImpactPoint.ToCompactString()), true, true, FLinearColor(.5f, .5f, 1.f), 3.5f, FName("DigImpactPoint"));
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("RelativeHit: %s"), *RelativeHit.ToCompactString()), true, true, FLinearColor(0.f, 1.f, 1.f), 3.5f, FName("DigRelativeHit"));
			ILemmDestructible::Execute_ApplyDestructionAtLocation(Hit.GetActor(), RelativeHit);
		}
	}
}