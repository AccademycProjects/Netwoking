// Copyright Epic Games, Inc. All Rights Reserved.

#include "NetwokingPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Netwoking.h"
#include "Widgets/Input/SVirtualJoystick.h"

#pragma region Unreal Events

void ANetwokingPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Only spawn touch controls on local player controllers.
	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			MobileControlsWidget->AddToPlayerScreen(0);
		}
		else
		{
			UE_LOG(LogNetwoking, Error, TEXT("Could not spawn mobile controls widget."));
		}
	}
}

void ANetwokingPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Only add IMCs for local player controllers.
	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				if (CurrentContext)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}

			// Only add these IMCs if we're not using mobile touch input.
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					if (CurrentContext)
					{
						Subsystem->AddMappingContext(CurrentContext, 0);
					}
				}
			}
		}
	}
}

#pragma endregion

#pragma region Touch Controls API

bool ANetwokingPlayerController::ShouldUseTouchControls() const
{
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

#pragma endregion

#pragma region UI API

void ANetwokingPlayerController::Client_PushUI_Implementation(TSubclassOf<UUserWidget> WidgetClass, int32 ZOrder)
{
	PushUI(WidgetClass, ZOrder);
}

void ANetwokingPlayerController::Client_ClearPushedUI_Implementation()
{
	ClearPushedUI();
}

UUserWidget* ANetwokingPlayerController::PushUI(TSubclassOf<UUserWidget> WidgetClass, int32 ZOrder)
{
	if (!IsLocalPlayerController())
	{
		return nullptr;
	}

	if (!WidgetClass)
	{
		UE_LOG(LogNetwoking, Warning, TEXT("PushUI failed: WidgetClass is null."));
		return nullptr;
	}

	UUserWidget* NewWidget = CreateWidget<UUserWidget>(this, WidgetClass);

	if (!NewWidget)
	{
		UE_LOG(LogNetwoking, Error, TEXT("PushUI failed: could not create widget."));
		return nullptr;
	}

	NewWidget->AddToPlayerScreen(ZOrder);
	PushedWidgets.Add(NewWidget);

	return NewWidget;
}

void ANetwokingPlayerController::ClearPushedUI()
{
	for (UUserWidget* Widget : PushedWidgets)
	{
		if (Widget)
		{
			Widget->RemoveFromParent();
		}
	}

	PushedWidgets.Empty();
}

#pragma endregion
