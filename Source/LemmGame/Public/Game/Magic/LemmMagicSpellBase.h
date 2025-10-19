#pragma once

#include "LemmMagicSpellBase.generated.h"

UCLASS(Abstract)
class ULemmMagicSpellBase : public UObject
{
	GENERATED_BODY()

public:
	ULemmMagicSpellBase();

	virtual void	  DoSpellEffect();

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