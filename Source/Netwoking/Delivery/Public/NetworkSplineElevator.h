#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActivatableInterface.h"
#include "NetworkSplineElevator.generated.h"

class UStaticMeshComponent;
class ASplinePathActor;

/**
 * Networked elevator platform that moves along an external spline path.
 *
 * Responsibilities:
 * - Uses a separate ASplinePathActor as movement path.
 * - Moves from start to end when activated.
 * - Moves from end to start when deactivated.
 * - Keeps the path actor static.
 * - Moves the whole elevator actor, so replicated movement works correctly.
 */
UCLASS()
class NETWOKING_API ANetworkSplineElevator : public AActor, public IActivatableInterface
{
	GENERATED_BODY()

#pragma region Components

protected:

	/** Visible elevator platform. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* PlatformMesh;

#pragma endregion

#pragma region Path Settings

protected:

	/** External spline actor used as movement path. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Elevator|Path")
	ASplinePathActor* PathActor;

	/** If true, the elevator starts at the end of the spline. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Elevator|Path")
	bool bStartActive = false;

	/** If true, the elevator keeps a flat world rotation instead of following the spline rotation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Elevator|Path")
	bool bKeepWorldUpright = true;

#pragma endregion

#pragma region Movement Settings

protected:

	/** Movement speed along the spline, in Unreal units per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Elevator|Movement", meta=(ClampMin="0.0"))
	float MovementSpeed = 250.0f;

	/** If true, ticking is disabled when the elevator reaches its target. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Elevator|Optimization")
	bool bDisableTickWhenIdle = true;

#pragma endregion

#pragma region Runtime State

protected:

	/** True when the elevator target is the end of the spline. */
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Elevator|State")
	bool bIsActive = false;

	/** Current distance along the external spline. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Elevator|State")
	float CurrentDistanceOnSpline = 0.0f;

	/** Target distance along the external spline. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Elevator|State")
	float TargetDistanceOnSpline = 0.0f;

#pragma endregion

#pragma region Unreal Events

public:

	/** Constructor. */
	ANetworkSplineElevator();

protected:

	/** Initializes elevator position. */
	virtual void BeginPlay() override;

	/** Moves the elevator on the server. */
	virtual void Tick(float DeltaTime) override;

	/** Registers replicated properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

#pragma region Activatable Interface

public:

	/** Moves the elevator toward the end of the path. */
	virtual void Activate_Implementation(AActor* InstigatorActor) override;

	/** Moves the elevator back to the start of the path. */
	virtual void Deactivate_Implementation(AActor* InstigatorActor) override;

	/** Toggles the elevator target. */
	virtual void Toggle_Implementation(AActor* InstigatorActor) override;

#pragma endregion

#pragma region Elevator Logic

protected:

	/** Sets active state and updates target distance. Server only. */
	void SetElevatorActive(bool bNewIsActive);

	/** Moves the elevator toward the current target. Server only. */
	void MoveAlongSpline(float DeltaTime);

	/** Applies location and rotation from the external spline. */
	void ApplySplineTransform(float Distance);

	/** Returns the assigned spline component, if valid. */
	class USplineComponent* GetPathSpline() const;

	/** Returns the current path length safely. */
	float GetPathLengthSafe() const;

	/** Returns true if the elevator has reached the current target. */
	bool HasReachedTarget() const;

#pragma endregion
};
