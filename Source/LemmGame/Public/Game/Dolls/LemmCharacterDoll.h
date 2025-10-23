#pragma once

#include "Game/Magic/LemmMagicAffectable.h"
#include "GameFramework/Character.h"

#include "LemmCharacterDoll.generated.h"

class UNavigationInvokerComponent;
class ULemmDollBehaviorBase;
class UStateTreeComponent;

UCLASS()
class ALemmCharacterDoll : public ACharacter, public ILemmMagicAffectable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UNavigationInvokerComponent> NavigationInvokerComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	bool bRoamingEnabled;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	FVector RoamingDirection;
	
public:
	ALemmCharacterDoll();

	static FName NavigationInvokerName;

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void SetRoamingDirection(FVector InValue);
	void SetRoamingEnabled(bool bInState);

	/* ILemmMagicAffectable */

	virtual void BeginReceiveMagic_Implementation(ULemmMagicSpellBase* Spell, FVector SpellNormal) override;
	virtual void EndReceiveMagic_Implementation() override;
	
	/* */
	
	static FORCEINLINE float GetDefaultMaxWalkSpeed() { return 44.384f; }
	static FORCEINLINE float GetDefaultLedgeCheckThreshold() { return 4124.9865f; }
};
