#include "Input/LemmInputConfig.h"

#include "LemmGame/LemmLogChannels.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmInputConfig)

ULemmInputConfig::ULemmInputConfig()
{
	GameControls = nullptr;
	GameInputs = TArray<FLemmTaggedInputAction>();
}

const UInputAction* ULemmInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (const FLemmTaggedInputAction& Action : GameInputs)
	{
		if (Action.InputAction && (Action.InputTag == InputTag))
		{
			return Action.InputAction;
		}
	}
	if (bLogNotFound)
	{
		UE_LOG(LogLemmGame, Error, TEXT("Can't find NativeInputAction for InputTag [%s] on InputConfig [%s]."), *InputTag.ToString(), *GetNameSafe(this));
	}
	return nullptr;
}