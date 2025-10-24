#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSecondaryHeartsCard.generated.h"

UCLASS()
class ULemmMagicSpellSecondaryHeartsCard : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSecondaryHeartsCard();

	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
