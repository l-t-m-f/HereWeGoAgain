#include "Game/Buffs/LemmBuffRingActor.h"

#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "Game/Buffs/LemmBuffComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/LemmPlayerAvatar.h"

FName ALemmBuffRingActor::StaticMeshName("RingMesh");
FName ALemmBuffRingActor::SphereName("InnerSphere");
#if WITH_EDITORONLY_DATA
FName ALemmBuffRingActor::ArrowName("EditorArrow");
#endif

const TCHAR* ALemmBuffRingActor::BuffRingMeshRef(TEXT("/Script/Engine.StaticMesh'/Game/LevelPrototyping/BuffRing/SM_LemmBuffRing.SM_LemmBuffRing'"));

ALemmBuffRingActor::ALemmBuffRingActor()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(StaticMeshName);
	SetRootComponent(StaticMeshComponent);
	if (UStaticMesh* RingMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(BuffRingMeshRef).Object; IsValid(RingMesh) == true)
	{
		StaticMeshComponent->SetStaticMesh(RingMesh);
	}
	StaticMeshComponent->CastShadow = false;

	constexpr float DefaultSphereLineThickness(1.5f);
	SphereComponent = CreateDefaultSubobject<USphereComponent>(SphereName);
	SphereComponent->SetupAttachment(GetRootComponent());
	SphereComponent->InitSphereRadius(180.0184f - 1.5f);
	SphereComponent->SetLineThickness(DefaultSphereLineThickness);
	SphereComponent->ShapeColor = FColor(155, 135, 0);
	SphereComponent->SetHiddenInGame(false);

	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ALemmBuffRingActor::OnInnerSphereBeginOverlap);

#if WITH_EDITORONLY_DATA
	constexpr float DefaultArrowLength(150.f);
	constexpr float DefaultArrowSize(1.f);
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(ArrowName);
	ArrowComponent->SetupAttachment(GetRootComponent());
	ArrowComponent->SetTreatAsASprite(false);
	ArrowComponent->ArrowColor = FColor(255, 255, 0);
	ArrowComponent->ArrowLength = DefaultArrowLength;
	ArrowComponent->ArrowSize = DefaultArrowSize;
	ArrowComponent->SetHiddenInGame(false);
#endif
}

void ALemmBuffRingActor::OnInnerSphereBeginOverlap(UPrimitiveComponent* PrimitiveComponent, AActor* Actor, UPrimitiveComponent* PrimitiveComponent1, int I, bool bArg, const FHitResult& HitResult)
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.IsTimerActive(Cooldown))
	{
		return;
	}
	const ALemmPlayerAvatar* OverlappingPlayerAvatar = Cast<ALemmPlayerAvatar>(Actor);
	if (IsValid(OverlappingPlayerAvatar) == false)
	{
		return;
	}
	ULemmBuffComponent* PlayerAvatarBuffs = OverlappingPlayerAvatar->GetBuffs();
	PlayerAvatarBuffs->ApplySpeedBuff(GetDefaultSpeedBuff());
	TimerManager.SetTimer(Cooldown, FTimerDelegate().CreateUObject(this, &ALemmBuffRingActor::OnCooldownFinished), 8.f, false);
	SphereComponent->SetHiddenInGame(true);
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Speed boost received!")), true, true, FLinearColor::Blue, 3.5f, FName(__func__));
}

void ALemmBuffRingActor::OnCooldownFinished()
{
	SphereComponent->SetHiddenInGame(false);
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("Ring regenerated!")), true, true, FLinearColor(1.f, .7f, 0.f), 3.5f, FName(__func__));
}