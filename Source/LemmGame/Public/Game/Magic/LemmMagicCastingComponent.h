#pragma once

#include "LemmMagicSpellSpades.h"

#include "LemmMagicCastingComponent.generated.h"

class ULemmMagicSpellBase;

UCLASS(Blueprintable, meta = (BlueprintSpawnableComponent))
class ULemmMagicCastingComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<ULemmMagicSpellBase> NextSpell;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<APawn> OwningPawn;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FVector SpellStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FVector SpellEnd;

public:
	ULemmMagicCastingComponent();

	virtual void BeginPlay() override;

	void		 SetNextSpellMagic(const TSubclassOf<ULemmMagicSpellBase> SpellClass);
	void		 SetOwningPawn(APawn* InPawn);

	void		 TryCastNextSpell();

protected:
	bool CanCastNextSpell() const;

	UFUNCTION(BlueprintImplementableEvent)
	void K2_DoSpellCastBlueprintDecorativeEffect();

	UFUNCTION(BlueprintCallable)
	void			   CastNextSpell();

	static FORCEINLINE TSubclassOf<ULemmMagicSpellBase> GetDefaultMagic() { return ULemmMagicSpellSpades::StaticClass(); }
};