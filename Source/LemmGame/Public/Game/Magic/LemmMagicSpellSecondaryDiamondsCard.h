#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSecondaryDiamondsCard.generated.h"

UCLASS()
class ULemmMagicSpellSecondaryDiamondsCard : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSecondaryDiamondsCard();
	
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
