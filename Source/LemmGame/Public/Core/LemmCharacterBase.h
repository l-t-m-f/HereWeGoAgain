#pragma once

#include "GameFramework/Character.h"

#include "LemmCharacterBase.generated.h"

class UStateTreeComponent;

UCLASS()
class ALemmCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ALemmCharacterBase();

	UFUNCTION()
	void					 RequestRoamFromControllerBecauseLanded(const FHitResult& Hit);

	static FORCEINLINE float GetDefaultMaxWalkSpeed() { return 344.384f; }
	static FORCEINLINE float GetDefaultLedgeCheckThreshold() { return 4124.9865f; }
};
