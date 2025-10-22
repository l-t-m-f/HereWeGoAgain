#pragma once

#include "LemmInteractible.generated.h"

UINTERFACE(Blueprintable)
class LEMMGAME_API ULemmInteractible : public UInterface
{
	GENERATED_BODY()
};

class ILemmInteractible
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TryBeginInteract(AActor* InSource);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TryCancelInteract(AActor* InSource);

protected:
	virtual bool CanInteract() const = 0;

	UFUNCTION(BlueprintNativeEvent)
	void BeginInteract(AActor* InSource);

	UFUNCTION(BlueprintNativeEvent)
	void EndInteract(AActor* InSource);
};