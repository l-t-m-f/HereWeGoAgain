#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSecondarySpadesCard.generated.h"

UCLASS()
class ULemmMagicSpellSecondarySpadesCard : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSecondarySpadesCard();
	
	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector SpellNormal) override;
};
