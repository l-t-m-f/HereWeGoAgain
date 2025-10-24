#include "LemmGameplayTags.h"

#include "LemmLogChannels.h"

namespace LemmTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "Move input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look, "InputTag.Look", "Look input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Elevate, "InputTag.Elevate", "Elevate input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_PrimaryMagicCast, "InputTag.PrimaryMagicCast", "Primary magic cast input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_SecondaryMagicCast, "InputTag.SecondaryMagicCast", "Secondary magic cast input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_SecondaryMagicPick, "InputTag.SecondaryMagicPick", "Secondary magic pick input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hop, "InputTag.Hop", "Hop input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Dash, "InputTag.Dash", "Dash input.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_SpeedUp, "InputTag.SpeedUp", "Speed Up input.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(BuffTag_RingMaxWalkSpeed, "BuffTag.RingMaxWalkSpeed", "Ring MaxWalkSpeed buff.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(BuffTag_SpeedUpAction, "BuffTag.SpeedUpAction", "SpeedUpAction buff.");

	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString)
	{
		const UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
		FGameplayTag				Tag = Manager.RequestGameplayTag(FName(*TagString), false);

		if (!Tag.IsValid() && bMatchPartialString)
		{
			FGameplayTagContainer AllTags;
			Manager.RequestAllGameplayTags(AllTags, true);

			for (const FGameplayTag& TestTag : AllTags)
			{
				if (TestTag.ToString().Contains(TagString))
				{
					UE_LOG(LogLemmGame, Display, TEXT("Could not find exact match for tag [%s] but found partial match on tag [%s]."), *TagString, *TestTag.ToString());
					Tag = TestTag;
					break;
				}
			}
		}

		return Tag;
	}
} // namespace LemmTags