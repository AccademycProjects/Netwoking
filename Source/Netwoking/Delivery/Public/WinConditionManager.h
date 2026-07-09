#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActivatableInterface.h"
#include "WinConditionManager.generated.h"

class APressurePlate;
class UUserWidget;

/**
 * Coop win condition manager.
 *
 * Responsibilities:
 * - Receives activation/deactivation calls from two pressure plates.
 * - Checks if both plates are pressed at the same time.
 * - Triggers the win state only once.
 * - Asks every player controller to show a generic win UI widget.
 */
UCLASS()
class NETWOKING_API AWinConditionManager : public AActor, public IActivatableInterface
{
	GENERATED_BODY()

#pragma region Settings

protected:

	/** First required pressure plate. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Win Condition")
	AActor* RequiredPlateA;

	/** Second required pressure plate. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Win Condition")
	AActor* RequiredPlateB;

	/** Widget shown to all players when the win condition is completed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Win Condition|UI")
	TSubclassOf<UUserWidget> WinWidgetClass;

	/** Z order used when adding the win widget to the player screen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Win Condition|UI")
	int32 WinWidgetZOrder = 10;

#pragma endregion

#pragma region Runtime State

protected:

	/** True when the first required plate is pressed. */
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Win Condition")
	bool bPlateAPressed = false;

	/** True when the second required plate is pressed. */
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Win Condition")
	bool bPlateBPressed = false;

	/** True after the win condition has been completed. */
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category="Win Condition")
	bool bHasWon = false;

#pragma endregion

#pragma region Unreal Events

public:

	/** Constructor. */
	AWinConditionManager();

protected:

	/** Registers replicated properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

#pragma region Activatable Interface

public:

	/** Called by a pressure plate when it becomes pressed. */
	virtual void Activate_Implementation(AActor* InstigatorActor) override;

	/** Called by a pressure plate when it becomes released. */
	virtual void Deactivate_Implementation(AActor* InstigatorActor) override;

	/** Unused for the win condition. */
	virtual void Toggle_Implementation(AActor* InstigatorActor) override;

#pragma endregion

#pragma region Win Logic

protected:

	/** Updates the state of the plate that called this manager. */
	void SetPlateState(AActor* InstigatorActor, bool bIsPressed);

	/** Checks whether both required plates are pressed. */
	void CheckWinCondition();

	/** Triggers the win state. */
	void TriggerWin();

	/** Shows the configured win UI to every connected player. */
	void ShowWinUIToAllPlayers();

#pragma endregion

#pragma region Getters

public:

	/** Returns true if the win condition has already been completed. */
	UFUNCTION(BlueprintPure, Category="Win Condition")
	bool HasWon() const { return bHasWon; }

#pragma endregion
};
