#include "Delivery/Public/WinConditionManager.h"

#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "NetwokingPlayerController.h"

#pragma region Constructor

AWinConditionManager::AWinConditionManager()
{
	PrimaryActorTick.bCanEverTick = false;

	bReplicates = true;
}

#pragma endregion

#pragma region Unreal Events

void AWinConditionManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWinConditionManager, bPlateAPressed);
	DOREPLIFETIME(AWinConditionManager, bPlateBPressed);
	DOREPLIFETIME(AWinConditionManager, bHasWon);
}

#pragma endregion

#pragma region Activatable Interface

void AWinConditionManager::Activate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetPlateState(InstigatorActor, true);
}

void AWinConditionManager::Deactivate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetPlateState(InstigatorActor, false);
}

void AWinConditionManager::Toggle_Implementation(AActor* InstigatorActor)
{
	// Intentionally unused.
	// Win condition plates behave as hold triggers, not toggle switches.
}

#pragma endregion

#pragma region Win Logic

void AWinConditionManager::SetPlateState(AActor* InstigatorActor, bool bIsPressed)
{
	if (bHasWon)
	{
		return;
	}

	if (InstigatorActor == RequiredPlateA)
	{
		bPlateAPressed = bIsPressed;
	}
	else if (InstigatorActor == RequiredPlateB)
	{
		bPlateBPressed = bIsPressed;
	}
	else
	{
		return;
	}

	CheckWinCondition();
}

void AWinConditionManager::CheckWinCondition()
{
	if (bHasWon)
	{
		return;
	}

	if (bPlateAPressed && bPlateBPressed)
	{
		TriggerWin();
	}
}

void AWinConditionManager::TriggerWin()
{
	if (bHasWon)
	{
		return;
	}

	bHasWon = true;

	ShowWinUIToAllPlayers();
}

void AWinConditionManager::ShowWinUIToAllPlayers()
{
	if (!WinWidgetClass)
	{
		return;
	}

	UWorld* World = GetWorld();

	if (!World)
	{
		return;
	}

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (ANetwokingPlayerController* PlayerController = Cast<ANetwokingPlayerController>(It->Get()))
		{
			PlayerController->Client_PushUI(WinWidgetClass, WinWidgetZOrder);
		}
	}
}

#pragma endregion
