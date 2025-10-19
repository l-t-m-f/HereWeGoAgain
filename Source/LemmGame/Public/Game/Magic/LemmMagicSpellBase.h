#pragma once

#include "LemmMagicSpellBase.generated.h"

UCLASS(Abstract)
class ULemmMagicSpellBase : public UObject
{
	GENERATED_BODY()

public:
	ULemmMagicSpellBase();
	
	virtual void DoSpellEffect();
};