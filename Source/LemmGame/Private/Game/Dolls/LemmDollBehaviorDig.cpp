#include "Game/Dolls/LemmDollBehaviorDig.h"

#include "Components/CapsuleComponent.h"
#include "Game/Dolls/LemmCharacterDoll.h"
#include "Game/LemmDestructibleMeshActor.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmDollBehaviorDig)

ULemmDollBehaviorDig::ULemmDollBehaviorDig()
{
	SetTaskExecutionFrequency(1.f);
}

void ULemmDollBehaviorDig::UnregisterBehavior()
{
	Super::UnregisterBehavior();
}

void ULemmDollBehaviorDig::RegisterBehavior(ALemmCharacterDoll* InDoll)
{
	Super::RegisterBehavior(InDoll);
	ExecuteBehavior();
}

void ULemmDollBehaviorDig::ExecuteBehavior()
{
	Super::ExecuteBehavior();
}

void ULemmDollBehaviorDig::BehaviorTasks()
{
	constexpr float			 DigDistance(75.f);
	constexpr float			 DigPreviewTime(.8f);
	constexpr float			 PreviewTraceThickness(2.f);
	const UCapsuleComponent* OwningDollCapsule = GetOwningDoll()->GetCapsuleComponent();
	const FVector			 OwningDollDownVector = UKismetMathLibrary::NegateVector(GetOwningDoll()->GetActorUpVector());

	TraceStart = GetOwningDoll()->GetActorLocation();
	TraceStart.Z -= OwningDollCapsule->GetScaledCapsuleHalfHeight();
	TraceEnd = TraceStart + OwningDollDownVector * DigDistance;
	DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor(225, 195, 25), false, DigPreviewTime, false, PreviewTraceThickness);

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	FTimerDelegate SpellDelegate = FTimerDelegate();
	SpellDelegate.BindUObject(this, &ULemmDollBehaviorDig::TryConnectDig);
	TimerManager.SetTimer(DigTask, SpellDelegate, DigPreviewTime, false);
}

void ULemmDollBehaviorDig::TryConnectDig()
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
		if (ALemmDestructibleMeshActor* Destructible = Cast<ALemmDestructibleMeshActor>(Hit.GetActor()))
		{
			const UDynamicMeshComponent* MeshComp = Destructible->GetDynamicMeshComponent();
			const FVector RelativeHit = MeshComp->GetComponentTransform().InverseTransformPosition(Hit.ImpactPoint);
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("ImpactPoint: %s"), *Hit.ImpactPoint.ToCompactString()), true, true, FLinearColor(.5f, .5f, 1.f), 3.5f, FName("DigImpactPoint"));
			UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("RelativeHit: %s"), *RelativeHit.ToCompactString()), true, true, FLinearColor(0.f, 1.f, 1.f), 3.5f, FName("DigRelativeHit"));
			Destructible->CarveHole(RelativeHit);
		}
	}
}