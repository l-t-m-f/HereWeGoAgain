#pragma once

#include "LemmMagicSpellPrimary.h"

#include "LemmMagicCastingComponent.generated.h"

UCLASS(Blueprintable, meta = (BlueprintSpawnableComponent))
class ULemmMagicCastingComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess))
	int32 SecondaryMagic;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<APawn> OwningPawn;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FVector SpellStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FVector SpellEnd;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TArray<bool> HeldCards;

public:
	ULemmMagicCastingComponent();

	static TArray<TSubclassOf<ULemmMagicSpellBase>> SpellBar;

	void											GainCard(int32 CardID);
	void											UseCard(int32 CardID);
	void											SetOwningPawn(APawn* InPawn);
	void											TryCastMagic(bool bSecondary);
	void											IncrementSecondaryMagic();
	void											DecrementSecondaryMagic();
	int32											GetSecondaryMagicIndex() const;

protected:
	bool CanCastMagic(const bool bSecondary) const;

	UFUNCTION(BlueprintImplementableEvent)
	void K2_DoCastMagicBlueprintDecorativeEffect(TSubclassOf<ULemmMagicSpellBase> SpellClass);

	UFUNCTION(BlueprintCallable)
	void		CastMagic(TSubclassOf<ULemmMagicSpellBase> SpellClass);

	FORCEINLINE TSubclassOf<ULemmMagicSpellBase> GetPrimaryMagic() const { return ULemmMagicSpellPrimary::StaticClass(); }

	FORCEINLINE TSubclassOf<ULemmMagicSpellBase> GetSecondaryMagic() const { return SpellBar[SecondaryMagic]; }
};