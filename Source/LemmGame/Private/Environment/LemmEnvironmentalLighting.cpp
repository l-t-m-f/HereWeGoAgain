#include "Environment/LemmEnvironmentalLighting.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LemmEnvironmentalLighting)

FName ALemmEnvironmentalLighting::DirectionalLightName("SunLight");
FName ALemmEnvironmentalLighting::SkyLightName("SkyLight");
FName ALemmEnvironmentalLighting::ExponentialHeightFogName("Fog");

ALemmEnvironmentalLighting::ALemmEnvironmentalLighting()
{
	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(SceneComponent);
	SceneComponent->SetMobility(EComponentMobility::Stationary);

	DirectionalLightComponent = CreateDefaultSubobject<UDirectionalLightComponent>(DirectionalLightName);
	DirectionalLightComponent->SetupAttachment(GetRootComponent());
	DirectionalLightComponent->SetMobility(EComponentMobility::Stationary);

	SkyLightComponent = CreateDefaultSubobject<USkyLightComponent>(SkyLightName);
	SkyLightComponent->SetupAttachment(GetRootComponent());
	SkyLightComponent->SetMobility(EComponentMobility::Stationary);

	ExponentialHeightFogComponent = CreateDefaultSubobject<UExponentialHeightFogComponent>(ExponentialHeightFogName);
	ExponentialHeightFogComponent->SetupAttachment(GetRootComponent());
	ExponentialHeightFogComponent->SetMobility(EComponentMobility::Stationary);
}