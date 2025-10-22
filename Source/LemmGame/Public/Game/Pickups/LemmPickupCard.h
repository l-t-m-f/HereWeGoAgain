#pragma once

#include "Game/Pickups/LemmPickupBase.h"

#include "LemmPickupCard.generated.h"

class ULemmMagicSpellBase;
UCLASS()
class ALemmPickupCard : public ALemmPickupBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TSubclassOf<ULemmMagicSpellBase> GrantedSpell;
	
public:
	ALemmPickupCard();
	
	static const TCHAR* CardMeshRef;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void LifeSpanExpired() override;
	virtual void		BeginInteract_Implementation(AActor* InSource) override;

private:
	void SetRandomSuit();
	
};