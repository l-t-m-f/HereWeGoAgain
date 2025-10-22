#pragma once

#include "GameFramework/GameStateBase.h"

#include "LemmGameStateBase.generated.h"

class ULemmVictoryComponent;
UCLASS()
class ALemmGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<ULemmVictoryComponent> VictoryComponent;
	
public:
	ALemmGameStateBase();

	static FName VictoryName;
};
