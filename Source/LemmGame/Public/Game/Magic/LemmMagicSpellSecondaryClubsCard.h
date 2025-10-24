#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellSecondaryClubsCard.generated.h"

UCLASS()
class ULemmMagicSpellSecondaryClubsCard : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellSecondaryClubsCard();

	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
