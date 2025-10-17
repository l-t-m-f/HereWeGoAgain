#pragma once

#include "GameFramework/Character.h"

#include "LemmCharacterBase.generated.h"

class UStateTreeComponent;

UCLASS()
class ALemmCharacterBase : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UStateTreeComponent> StateTreeComponent;
	
public:
	ALemmCharacterBase();
	
	static FName StateTreeName;
};
