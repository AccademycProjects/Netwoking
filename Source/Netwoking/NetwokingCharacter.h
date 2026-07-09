// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "NetwokingCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 * Player-controllable third person character.
 *
 * Responsibilities:
 * - Handles movement, look and jump input.
 * - Handles sprint input.
 * - Keeps sprint replicated correctly for multiplayer.
 *
 * Notes:
 * - The default walk speed is read from the Character Movement Component.
 * - Sprint speed is exposed to Blueprint.
 */
UCLASS(abstract)
class ANetwokingCharacter : public ACharacter
{
	GENERATED_BODY()

#pragma region Components

private:

	/** Camera boom positioning the camera behind the character. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera used by the player. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	UCameraComponent* FollowCamera;

#pragma endregion

#pragma region Input Actions

protected:

	/** Jump input action. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* JumpAction;

	/** Move input action. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* MoveAction;

	/** Look input action. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* LookAction;

	/** Mouse look input action. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* MouseLookAction;

	/** Sprint input action. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* SprintAction;

#pragma endregion

#pragma region Movement Settings

protected:

	/** Sprint movement speed. The normal walk speed is read from CharacterMovement->MaxWalkSpeed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement|Sprint", meta=(ClampMin="0.0"))
	float SprintSpeed = 850.0f;

	/** Cached walk speed read from the Character Movement Component at BeginPlay. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Movement|Sprint")
	float CachedWalkSpeed = 500.0f;

	/** True when this character is currently sprinting. Replicated for multiplayer consistency. */
	UPROPERTY(ReplicatedUsing=OnRep_IsSprinting, VisibleInstanceOnly, BlueprintReadOnly, Category="Movement|Sprint")
	bool bIsSprinting = false;

#pragma endregion

#pragma region Unreal Events

public:

	/** Constructor. */
	ANetwokingCharacter();

protected:

	/** Called when the game starts. Used to cache the default walk speed. */
	virtual void BeginPlay() override;

	/** Initializes input action bindings. */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Registers replicated properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

#pragma region Input Handlers

protected:

	/** Called for movement input. */
	void Move(const FInputActionValue& Value);

	/** Called for look input. */
	void Look(const FInputActionValue& Value);

	/** Called when sprint input starts. */
	void SprintStart();

	/** Called when sprint input ends. */
	void SprintEnd();

#pragma endregion

#pragma region Movement API

public:

	/** Handles move inputs from either controls or UI interfaces. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump released inputs from either controls or UI interfaces. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	/** Requests sprint state change. Safe to call from input or Blueprint. */
	UFUNCTION(BlueprintCallable, Category="Movement|Sprint")
	void SetSprinting(bool bNewIsSprinting);

protected:

	/** Applies the sprint state locally by changing CharacterMovement->MaxWalkSpeed. */
	void ApplySprintState();

	/** Server-authoritative sprint request. */
	UFUNCTION(Server, Reliable)
	void ServerSetSprinting(bool bNewIsSprinting);

	/** Called when bIsSprinting is replicated. */
	UFUNCTION()
	void OnRep_IsSprinting();

#pragma endregion

#pragma region Getters

public:

	/** Returns CameraBoom subobject. */
	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject. */
	FORCEINLINE UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	/** Returns whether this character is currently sprinting. */
	UFUNCTION(BlueprintPure, Category="Movement|Sprint")
	FORCEINLINE bool IsSprinting() const { return bIsSprinting; }

#pragma endregion
};
