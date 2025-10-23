#pragma once

#include "LemmMagicSpellBase.h"

#include "LemmMagicSpellHearts.generated.h"

UCLASS()
class ULemmMagicSpellHearts : public ULemmMagicSpellBase
{
	GENERATED_BODY()
	
public:
	ULemmMagicSpellHearts();

	virtual void DoSpellEffect(AActor* Source, APawn* Target, FVector) override;
	
};
