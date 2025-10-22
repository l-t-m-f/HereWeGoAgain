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

	FLemmSpeedBuff(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InDuration)
		: HeadFragment(FLemmSpeedBuffHeadFragment(InTag, InMaxWalkSpeedBuff, 0))
		, Duration(InDuration)
	{
	}

	FLemmSpeedBuff(const FGameplayTag InTag, const float InMaxWalkSpeedBuff, const float InMaxAccelerationSpeedBuff, const float InDuration)
		: HeadFragment(FLemmSpeedBuffHeadFragment(InTag, InMaxWalkSpeedBuff, InMaxAccelerationSpeedBuff))
		, Duration(InDuration)
	{
	}

	FLemmSpeedBuff()
		: HeadFragment(FLemmSpeedBuffHeadFragment())
		, Duration(0)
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
	void		 ApplySpeedBuff(const FLemmSpeedBuff& SpeedBuff);

	virtual void BeginPlay() override;

private:
	void ClearSpeedBuff(const FLemmSpeedBuffHeadFragment SpeedBuff);
};
