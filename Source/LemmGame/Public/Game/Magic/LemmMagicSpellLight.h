#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellLight.generated.h"

UCLASS()
class ULemmMagicSpellLight : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellLight();
	
	virtual void DoSpellEffect() override;
};
