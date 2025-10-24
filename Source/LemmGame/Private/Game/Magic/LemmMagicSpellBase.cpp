#include "Game/Magic/LemmMagicSpellBase.h"

#include "Kismet/KismetSystemLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmMagicSpellBase)

ULemmMagicSpellBase::ULemmMagicSpellBase()
{
	SpellCastDistance = 10.f;
	SpellCastHeight = 45.f;
	SpellRange = 650.f;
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