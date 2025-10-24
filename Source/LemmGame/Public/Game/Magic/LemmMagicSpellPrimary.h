#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellPrimary.generated.h"

UCLASS()
class ULemmMagicSpellPrimary : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellPrimary();
	
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal) override;
};
