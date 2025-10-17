#include "LemmEnvironmentalLighting.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmEnvironmentalLighting)

FName ALemmEnvironmentalLighting::DirectionalLightName("SunLight");
FName ALemmEnvironmentalLighting::SkyLightName("SkyLight");
FName ALemmEnvironmentalLighting::SkyAtmosphereName("SkyAtmosphere");
FName ALemmEnvironmentalLighting::ExponentialHeightFogName("Fog");

ALemmEnvironmentalLighting::ALemmEnvironmentalLighting()
{
	DirectionalLightComponent = CreateDefaultSubobject<UDirectionalLightComponent>(DirectionalLightName);
	SkyLightComponent = CreateDefaultSubobject<USkyLightComponent>(SkyLightName);
	SkyAtmosphereComponent = CreateDefaultSubobject<USkyAtmosphereComponent>(SkyAtmosphereName);
	ExponentialHeightFogComponent = CreateDefaultSubobject<UExponentialHeightFogComponent>(ExponentialHeightFogName);
}