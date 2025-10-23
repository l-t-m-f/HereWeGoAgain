#pragma once

#include "LemmMagicAffectable.generated.h"

class ULemmMagicSpellBase;

UINTERFACE(Blueprintable)
class LEMMGAME_API ULemmMagicAffectable : public UInterface
{
	GENERATED_BODY()
};

class ILemmMagicAffectable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void
	BeginReceiveMagic(ULemmMagicSpellBase *Spell, FVector SpellNormal);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void
	EndReceiveMagic();
};