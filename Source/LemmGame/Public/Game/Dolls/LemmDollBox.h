#pragma once

#include "Game/Magic/LemmMagicAffectable.h"

#include "LemmDollBox.generated.h"

class ULemmMagicSpellBase;
class ALemmCharacterDoll;

UCLASS()
class ALemmDollBox : public AActor, public ILemmMagicAffectable
{

	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TSubclassOf<ALemmCharacterDoll> CharacterClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int OwningPlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true, MakeEditWidget = true))
	FVector SpawnOffset;

public:
	ALemmDollBox();

	static FName StaticMeshName;

	virtual void BeginPlay() override;

	/* LemmMagicAffectable impl */
	void BeginReceiveMagic_Implementation(ULemmMagicSpellBase *Spell) override;
	void EndReceiveMagic_Implementation() override;
	/* */

protected:
	UFUNCTION(BlueprintImplementableEvent)
	void K2_DoOnMagicAffectedBlueprintDecorativeEffect();

private:
	void RequestNewPawn();
};
