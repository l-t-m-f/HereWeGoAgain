#pragma once

#include "LemmEnvironmentalLighting.generated.h"

class UExponentialHeightFogComponent;
class USkyAtmosphereComponent;
class UVolumetricCloudComponent;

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
	TObjectPtr<USkyAtmosphereComponent> SkyAtmosphereComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UExponentialHeightFogComponent> ExponentialHeightFogComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	TObjectPtr<UVolumetricCloudComponent> VolumetricCloudComponent;
	
public:
	ALemmEnvironmentalLighting();

	static FName DirectionalLightName;
	static FName SkyLightName;
	static FName SkyAtmosphereName;
	static FName ExponentialHeightFogName;
	static FName VolumetricCloudName;
};
