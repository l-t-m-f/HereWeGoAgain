#pragma once

#include "GameFramework/Character.h"

#include "LemmCharacterDoll.generated.h"

class UStateTreeComponent;

UCLASS()
class ALemmCharacterDoll : public ACharacter
{
	GENERATED_BODY()

public:
	ALemmCharacterDoll();

	UFUNCTION()
	void					 RequestRoamFromControllerBecauseLanded(const FHitResult& Hit);

	static FORCEINLINE float GetDefaultMaxWalkSpeed() { return 344.384f; }
	static FORCEINLINE float GetDefaultLedgeCheckThreshold() { return 4124.9865f; }
};
