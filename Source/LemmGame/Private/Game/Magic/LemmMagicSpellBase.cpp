#include "Game/Magic/LemmMagicSpellBase.h"

#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellBase)

ULemmMagicSpellBase::ULemmMagicSpellBase()
	: SpellCastTime(.2f)
	, SpellCastDistance(0.f)
	, SpellCastHeight(0.f)
	, SpellRange(0.f)
{
}

AActor* ULemmMagicSpellBase::GetCastSource()
{
	return CastSource;
}
void ULemmMagicSpellBase::SetCastSource(AActor* InActor)
{
	CastSource = InActor;
}

void ULemmMagicSpellBase::DoSpellEffect(AActor* Source, APawn* Target, FVector)
{
	UKismetSystemLibrary::PrintWarning(FString::Printf(TEXT("Using base magic spell!")));
}