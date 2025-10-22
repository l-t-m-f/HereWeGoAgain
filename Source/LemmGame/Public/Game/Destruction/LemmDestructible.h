#pragma once

#include "LemmDestructible.generated.h"

UINTERFACE(Blueprintable)
class LEMMGAME_API ULemmDestructible : public UInterface
{
	GENERATED_BODY()
};

class ILemmDestructible
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ApplyDestructionAtLocation(FVector Location);
};