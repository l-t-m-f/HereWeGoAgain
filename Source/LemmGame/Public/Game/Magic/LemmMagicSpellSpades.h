#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSpades.generated.h"

UCLASS()
class ULemmMagicSpellSpades : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSpades();
	
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal) override;
};
