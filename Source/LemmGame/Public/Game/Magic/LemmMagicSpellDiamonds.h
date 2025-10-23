#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellDiamonds.generated.h"

UCLASS()
class ULemmMagicSpellDiamonds : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellDiamonds();
	
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
