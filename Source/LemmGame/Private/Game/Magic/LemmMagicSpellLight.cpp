#include "Game/Magic/LemmMagicSpellLight.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellLight)

ULemmMagicSpellLight::ULemmMagicSpellLight()
{
	SpellCastTime = .75f;
	SpellCastDistance = 20.f;
	SpellCastHeight = 97.f;
	SpellRange = 515.f;
}

void ULemmMagicSpellLight::DoSpellEffect()
{
	Super::DoSpellEffect();
}