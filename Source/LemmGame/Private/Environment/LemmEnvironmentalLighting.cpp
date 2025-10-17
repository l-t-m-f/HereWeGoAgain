#include "Environment/LemmEnvironmentalLighting.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmEnvironmentalLighting)

FName ALemmEnvironmentalLighting::DirectionalLightName("SunLight");
FName ALemmEnvironmentalLighting::SkyLightName("SkyLight");
FName ALemmEnvironmentalLighting::SkyAtmosphereName("SkyAtmosphere");
FName ALemmEnvironmentalLighting::ExponentialHeightFogName("Fog");
FName ALemmEnvironmentalLighting::VolumetricCloudName("Clouds");

ALemmEnvironmentalLighting::ALemmEnvironmentalLighting()
{
	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(SceneComponent);
	DirectionalLightComponent = CreateDefaultSubobject<UDirectionalLightComponent>(DirectionalLightName);
	DirectionalLightComponent->SetupAttachment(GetRootComponent());
	SkyLightComponent = CreateDefaultSubobject<USkyLightComponent>(SkyLightName);
	SkyLightComponent->SetupAttachment(GetRootComponent());
	SkyAtmosphereComponent = CreateDefaultSubobject<USkyAtmosphereComponent>(SkyAtmosphereName);
	SkyAtmosphereComponent->SetupAttachment(GetRootComponent());
	ExponentialHeightFogComponent = CreateDefaultSubobject<UExponentialHeightFogComponent>(ExponentialHeightFogName);
	ExponentialHeightFogComponent->SetupAttachment(GetRootComponent());
	VolumetricCloudComponent = CreateDefaultSubobject<UVolumetricCloudComponent>(VolumetricCloudName);
	VolumetricCloudComponent->SetupAttachment(GetRootComponent());
}