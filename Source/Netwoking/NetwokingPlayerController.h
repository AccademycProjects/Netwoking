// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NetwokingPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/**
 * Basic PlayerController class for a third person game.
 *
 * Responsibilities:
 * - Manages input mapping contexts.
 * - Spawns mobile touch controls when needed.
 * - Provides a generic client-side UI system for networked gameplay events.
 */
UCLASS(abstract)
class ANetwokingPlayerController : public APlayerController
{
	GENERATED_BODY()

#pragma region Input Settings

protected:

	/** Input Mapping Contexts. */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts excluded when touch controls are active. */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

#pragma endregion

#pragma region Touch Controls

protected:

	/** Mobile controls widget to spawn. */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget. */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use UMG touch controls even if not playing on mobile platforms. */
	UPROPERTY(EditAnywhere, Config, Category="Input|Touch Controls")
	bool bForceTouchControls = false;

#pragma endregion

#pragma region UI

protected:

	/** Currently pushed gameplay widgets. */
	UPROPERTY()
	TArray<TObjectPtr<UUserWidget>> PushedWidgets;

#pragma endregion

#pragma region Unreal Events

protected:

	/** Gameplay initialization. */
	virtual void BeginPlay() override;

	/** Input mapping context setup. */
	virtual void SetupInputComponent() override;

#pragma endregion

#pragma region Touch Controls API

protected:

	/** Returns true if the player should use UMG touch controls. */
	bool ShouldUseTouchControls() const;

#pragma endregion

#pragma region UI API

public:

	/** Requests this client to create and display a widget. */
	UFUNCTION(Client, Reliable, Category="UI")
	void Client_PushUI(TSubclassOf<UUserWidget> WidgetClass, int32 ZOrder = 0);

	/** Removes all widgets pushed through this PlayerController UI system. */
	UFUNCTION(Client, Reliable, Category="UI")
	void Client_ClearPushedUI();

protected:

	/** Creates and adds a widget to the local player's screen. */
	UFUNCTION(BlueprintCallable, Category="UI")
	UUserWidget* PushUI(TSubclassOf<UUserWidget> WidgetClass, int32 ZOrder = 0);

	/** Removes all widgets created through PushUI. */
	UFUNCTION(BlueprintCallable, Category="UI")
	void ClearPushedUI();

#pragma endregion
};
