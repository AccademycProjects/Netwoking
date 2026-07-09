#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActivatableInterface.h"
#include "NetworkHingedDoor.generated.h"

class UStaticMeshComponent;

/**
 * Networked hinged door.
 *
 * Responsibilities:
 * - Opens by rotating around its hinge pivot.
 * - Closes by rotating back to its initial rotation.
 * - Uses server-authoritative logic.
 * - Replicates movement to clients.
 *
 * Setup note:
 * - Place the actor pivot on the hinge.
 * - Offset the DoorMesh in Blueprint so it rotates around that hinge.
 */
UCLASS()
class NETWOKING_API ANetworkHingedDoor : public AActor, public IActivatableInterface
{
	GENERATED_BODY()

#pragma region Components

protected:

	/** Root pivot of the door. This should be placed on the hinge. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* HingeRoot;

	/** Visible door mesh. Offset this mesh in Blueprint from the hinge pivot. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* DoorMesh;

#pragma endregion

#pragma region Door Settings

protected:

	/** Door opening angle in degrees, relative to the closed yaw. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings")
	float OpenAngle = 90.0f;

	/** Rotation speed in degrees per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(ClampMin="0.0"))
	float RotationSpeed = 120.0f;

	/** If true, the door starts opened. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings")
	bool bStartOpen = false;

	/** If true, ticking is disabled when the door reaches its target rotation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Optimization")
	bool bDisableTickWhenIdle = true;

#pragma endregion

#pragma region Runtime State

protected:

	/** True when the door should be open. */
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Door|State")
	bool bIsOpen = false;

	/** Closed rotation cached at BeginPlay. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Door|State")
	FRotator ClosedRotation = FRotator::ZeroRotator;

	/** Target rotation based on bIsOpen. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Door|State")
	FRotator TargetRotation = FRotator::ZeroRotator;

#pragma endregion

#pragma region Unreal Events

public:

	/** Constructor. */
	ANetworkHingedDoor();

protected:

	/** Initializes door state. */
	virtual void BeginPlay() override;

	/** Rotates the door on the server. */
	virtual void Tick(float DeltaTime) override;

	/** Registers replicated properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

#pragma region Activatable Interface

public:

	/** Opens the door. */
	virtual void Activate_Implementation(AActor* InstigatorActor) override;

	/** Closes the door. */
	virtual void Deactivate_Implementation(AActor* InstigatorActor) override;

	/** Toggles the door open/closed. */
	virtual void Toggle_Implementation(AActor* InstigatorActor) override;

#pragma endregion

#pragma region Door Logic

protected:

	/** Sets the desired open state. Server only. */
	void SetDoorOpen(bool bNewIsOpen);

	/** Updates the target rotation from the current open state. */
	void RefreshTargetRotation();

	/** Moves the door toward its target rotation. Server only. */
	void RotateDoor(float DeltaTime);

	/** Returns true if the door reached the target rotation. */
	bool HasReachedTargetRotation() const;

#pragma endregion

#pragma region Getters

public:

	/** Returns whether the door is currently requested to be open. */
	UFUNCTION(BlueprintPure, Category="Door")
	bool IsOpen() const { return bIsOpen; }

#pragma endregion
};
