#include "Delivery/Public/SplinePathActor.h"

#include "Components/SplineComponent.h"

#pragma region Constructor

ASplinePathActor::ASplinePathActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("SplineComponent"));
	SplineComponent->SetupAttachment(SceneRoot);
}

#pragma endregion

#pragma region Spline API

float ASplinePathActor::GetSplineLength() const
{
	if (!SplineComponent)
	{
		return 0.0f;
	}

	return SplineComponent->GetSplineLength();
}

#pragma endregion