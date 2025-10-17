#pragma once

#include "NativeGameplayTags.h"

namespace LemmTags
{
	LEMMGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
	LEMMGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look);
	LEMMGAME_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Delevate);
	
	LEMMGAME_API	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString = false);
}
