#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SplinePathActor.generated.h"

class USplineComponent;

/**
 * Static spline path used by moving actors.
 *
 * This actor only owns the spline path.
 * It does not move and does not contain gameplay logic.
 */
UCLASS()
class NETWOKING_API ASplinePathActor : public AActor
{
	GENERATED_BODY()

#pragma region Components

protected:

	/** Root component. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* SceneRoot;

	/** Spline used as a reusable movement path. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USplineComponent* SplineComponent;

#pragma endregion

#pragma region Unreal Events

public:

	/** Constructor. */
	ASplinePathActor();

#pragma endregion

#pragma region Spline API

public:

	/** Returns the owned spline component. */
	UFUNCTION(BlueprintPure, Category="Spline Path")
	USplineComponent* GetSpline() const { return SplineComponent; }

	/** Returns the spline length. */
	UFUNCTION(BlueprintPure, Category="Spline Path")
	float GetSplineLength() const;

#pragma endregion
};
