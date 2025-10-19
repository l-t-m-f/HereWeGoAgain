#pragma once

#include "LemmMagicCastingComponent.generated.h"

class ULemmMagicSpellBase;

UCLASS()
class ULemmMagicCastingComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	float SpellCastTime;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	TObjectPtr<ULemmMagicSpellBase> NextSpell;

	UPROPERTY(VisibleAnywhere)
	FTimerHandle SpellCast;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = true))
	TObjectPtr<APawn> OwningPawn;
	
public:
	ULemmMagicCastingComponent();

	virtual void PostInitProperties() override;
	
protected:
	bool CanCastNextSpell() const;

public:
	void TryCastNextSpell();
	
	UFUNCTION(BlueprintImplementableEvent)
	void K2_DoNextSpellDecorativeEffect();

private:
	void TryConnectNextSpell();
	
};