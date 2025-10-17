#pragma once

#include "LemmEnvironmentalLighting.generated.h"

class UExponentialHeightFogComponent;
class USkyAtmosphereComponent;

UCLASS(Blueprintable)
class ALemmEnvironmentalLighting : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<UDirectionalLightComponent> DirectionalLightComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<USkyLightComponent> SkyLightComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<USkyAtmosphereComponent> SkyAtmosphereComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<UExponentialHeightFogComponent> ExponentialHeightFogComponent;
	
public:
	ALemmEnvironmentalLighting();

	static FName DirectionalLightName;
	static FName SkyLightName;
	static FName SkyAtmosphereName;
	static FName ExponentialHeightFogName;
};
