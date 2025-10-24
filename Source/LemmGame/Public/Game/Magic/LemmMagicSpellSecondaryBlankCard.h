#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSecondaryBlankCard.generated.h"

UCLASS()
class ULemmMagicSpellSecondaryBlankCard : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSecondaryBlankCard();

	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
