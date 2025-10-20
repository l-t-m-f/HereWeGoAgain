#pragma once

#include "GameFramework/Character.h"
#include "LemmDollBehaviorRoam.h"

#include "LemmCharacterDoll.generated.h"

class ULemmDollBehaviorBase;
class UStateTreeComponent;

UCLASS()
class ALemmCharacterDoll : public ACharacter
{
	GENERATED_BODY()

public:
	ALemmCharacterDoll();

	virtual void BeginPlay() override;
	
	static FORCEINLINE float GetDefaultMaxWalkSpeed() { return 344.384f; }
	static FORCEINLINE float GetDefaultLedgeCheckThreshold() { return 4124.9865f; }
};
