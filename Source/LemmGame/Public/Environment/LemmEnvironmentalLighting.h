#pragma once

#include "LemmEnvironmentalLighting.generated.h"

class UExponentialHeightFogComponent;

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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UExponentialHeightFogComponent> ExponentialHeightFogComponent;
	
public:
	ALemmEnvironmentalLighting();

	static FName DirectionalLightName;
	static FName SkyLightName;
	static FName ExponentialHeightFogName;
};
