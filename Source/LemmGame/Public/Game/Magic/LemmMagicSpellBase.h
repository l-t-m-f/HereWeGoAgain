#pragma once

#include "LemmMagicSpellBase.generated.h"

UCLASS(Abstract)
class ULemmMagicSpellBase : public UObject
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	TObjectPtr<AActor> CastSource;

public:
	ULemmMagicSpellBase();

	AActor*		 GetCastSource();
	void SetCastSource(AActor *InActor);
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float SpellCastTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float SpellCastDistance;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float SpellCastHeight;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float SpellRange;

public:
	FORCEINLINE float GetSpellCastTime() const { return SpellCastTime; }
	FORCEINLINE float GetSpellCastDistance() const { return SpellCastDistance; }
	FORCEINLINE float GetSpellCastHeight() const { return SpellCastHeight; }
	FORCEINLINE float GetSpellRange() const { return SpellRange; }
};