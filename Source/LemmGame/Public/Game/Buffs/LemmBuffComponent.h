#pragma once
#include "GameplayTagContainer.h"

#include "LemmBuffComponent.generated.h"

class UCharacterMovementComponent;

USTRUCT(BlueprintType)
struct FLemmSpeedBuffHeadFragment
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag BuffTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float MaxSpeedBuff;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BrakingDecelerationBuff;

	FLemmSpeedBuffHeadFragment(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InBrakingDecelerationBuff)
		: BuffTag(InTag)
		, MaxSpeedBuff(InMaxWalkSpeedBuff)
		, BrakingDecelerationBuff(InBrakingDecelerationBuff)
	{
	}

	FLemmSpeedBuffHeadFragment()
		: MaxSpeedBuff(0)
		, BrakingDecelerationBuff(0)
	{
	}
};

USTRUCT(BlueprintType)
struct FLemmSpeedBuff
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FLemmSpeedBuffHeadFragment HeadFragment;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Duration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bInfinite;

	FLemmSpeedBuff(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InDuration)
		: HeadFragment(FLemmSpeedBuffHeadFragment(InTag, InMaxWalkSpeedBuff, 0))
		, Duration(InDuration), bInfinite(false)
	{
	}

	FLemmSpeedBuff(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InMaxAccelerationSpeedBuff, const float InDuration)
		: HeadFragment(FLemmSpeedBuffHeadFragment(InTag, InMaxWalkSpeedBuff, InMaxAccelerationSpeedBuff))
		, Duration(InDuration), bInfinite(false)
	{
	}

	FLemmSpeedBuff(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InMaxAccelerationSpeedBuff, const float InDuration, const bool InInfinite)
		: HeadFragment(FLemmSpeedBuffHeadFragment(InTag, InMaxWalkSpeedBuff, InMaxAccelerationSpeedBuff))
		, Duration(InDuration), bInfinite(InInfinite)
	{
	}

	FLemmSpeedBuff()
		: HeadFragment(FLemmSpeedBuffHeadFragment())
		, Duration(0), bInfinite(false)
	{
	}
};

UCLASS()
class ULemmBuffComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess))
	TObjectPtr<UCharacterMovementComponent> RegisteredCharacterMovement;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess))
	TMap<FGameplayTag, FTimerHandle> Buffs;

public:
	ULemmBuffComponent();

	UFUNCTION(BlueprintCallable)
	FLemmSpeedBuffHeadFragment		 ApplySpeedBuff(const FLemmSpeedBuff& SpeedBuff);

	virtual void BeginPlay() override;

	void ClearSpeedBuff(const FLemmSpeedBuffHeadFragment SpeedBuff);
};
