#pragma once

#include "EnhancedInputComponent.h"
#include "LemmInputConfig.h"

#include "LemmInputComponent.generated.h"

class ULemmInputConfig;

UCLASS(Config=Input)
class ULemmInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	ULemmInputComponent(const FObjectInitializer &ObjectInitializer);
	
	template<class UserClass, typename FuncType>
	void BindNativeAction(const ULemmInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func, bool bLogIfNotFound);

};
template<class UserClass, typename FuncType>
void ULemmInputComponent::BindNativeAction(const ULemmInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func, bool bLogIfNotFound)
{
	check(InputConfig);
	if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag, bLogIfNotFound))
	{
		BindAction(IA, TriggerEvent, Object, Func);
	}
}