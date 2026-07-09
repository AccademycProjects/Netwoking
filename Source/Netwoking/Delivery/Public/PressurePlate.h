#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PressurePlate.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

/**
 * Physical pressure plate.
 *
 * Responsibilities:
 * - Detect valid actors standing on it.
 * - Activate targets when pressed.
 * - Deactivate targets when released.
 * - Run gameplay logic only on the server.
 * - Replicate pressed state.
 *
 */
UCLASS()
class NETWOKING_API APressurePlate : public AActor
{
	GENERATED_BODY()

#pragma region Components

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* PlateMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UBoxComponent* TriggerBox;

#pragma endregion

#pragma region Settings

protected:

	/** Actors activated/deactivated by this pressure plate. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Pressure Plate")
	TArray<AActor*> TargetActors;

	/** If set, only actors of this class can press the plate. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pressure Plate")
	TSubclassOf<AActor> ValidActorClass;

#pragma endregion

#pragma region Runtime State

protected:

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Pressure Plate")
	int32 CurrentValidOverlaps = 0;

	UPROPERTY(ReplicatedUsing=OnRep_IsPressed, VisibleInstanceOnly, BlueprintReadOnly, Category="Pressure Plate")
	bool bIsPressed = false;

#pragma endregion

#pragma region Unreal Events

public:

	APressurePlate();

protected:

	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

#pragma region Overlap Events

protected:

	UFUNCTION()
	void OnTriggerBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnTriggerEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

#pragma endregion

#pragma region Pressure Plate Logic

protected:

	bool IsValidPressingActor(AActor* Actor) const;

	void RefreshPressedState();

	void SetPressed(bool bNewIsPressed);

	UFUNCTION()
	void OnRep_IsPressed();

#pragma endregion

#pragma region Activation

protected:

	void ActivateTargets();

	void DeactivateTargets();

#pragma endregion

#pragma region Getters

public:

	UFUNCTION(BlueprintPure, Category="Pressure Plate")
	bool IsPressed() const { return bIsPressed; }

#pragma endregion
};
