#pragma once

#include "LemmEnvironmentalLighting.generated.h"

UCLASS(Blueprintable)
class ALemmEnvironmentalLighting : public AActor
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<USceneComponent> SceneComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UDirectionalLightComponent> DirectionalLightComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<USkyLightComponent> SkyLightComponent;
	
public:
	ALemmEnvironmentalLighting();

	static FName DirectionalLightName;
	static FName SkyLightName;
};
