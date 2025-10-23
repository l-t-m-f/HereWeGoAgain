#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellClubs.generated.h"

UCLASS()
class ULemmMagicSpellClubs : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellClubs();

	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
