#pragma once

#include "LemmUtilitiesLibrary.generated.h"

class ALemmPlayerState;
class ALemmHUD;
class ALemmPlayerAvatar;
class ALemmGameModeBase;
class ALemmPlayerController;
class ALemmGameStateBase;
UCLASS()
class ULemmUtilitiesLibrary : public UBlueprintFunctionLibrary
{

	GENERATED_BODY()

public:
	ULemmUtilitiesLibrary();

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmGameStateBase* GetProjectGameState(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmGameModeBase* GetProjectGameMode(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmPlayerController* GetProjectPlayerController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmPlayerAvatar* GetProjectPlayerCharacter(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmPlayerState* GetProjectPlayerState(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static ALemmHUD* GetProjectHUD(const UObject* WorldContextObject);
};
