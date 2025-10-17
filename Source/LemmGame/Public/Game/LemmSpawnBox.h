#pragma once

#include "LemmSpawnBox.generated.h"

class ALemmCharacterBase;

UCLASS()
class ALemmSpawnBox : public AActor
{
	
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TSubclassOf<ALemmCharacterBase> CharacterClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	int OwningPlayerID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true, MakeEditWidget = true))
	FVector SpawnOffset;
	
public:
	ALemmSpawnBox();

	static FName StaticMeshName;
	
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintInternalUseOnly)
	void		 RequestNewPawn(AActor* TouchedActor, FKey ButtonPressed);
};
