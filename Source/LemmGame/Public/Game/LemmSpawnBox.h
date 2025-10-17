#pragma once

#include "Interface/LemmMagicAffectable.h"

#include "LemmSpawnBox.generated.h"

class ALemmCharacterBase;

UCLASS()
class ALemmSpawnBox : public AActor, public ILemmMagicAffectable
{

	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TSubclassOf<ALemmCharacterBase> CharacterClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int OwningPlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true, MakeEditWidget = true))
	FVector SpawnOffset;

public:
	ALemmSpawnBox();

	static FName StaticMeshName;

	virtual void BeginPlay() override;

	/* LemmMagicAffectable impl */
	void BeginReceiveMagic_Implementation(AActor* InSource) override;
	void EndReceiveMagic_Implementation() override;
	/* */

private:
	void RequestNewPawn();
};
