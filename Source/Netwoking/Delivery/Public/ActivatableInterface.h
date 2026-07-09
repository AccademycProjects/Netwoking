#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ActivatableInterface.generated.h"

/**
 * UObject side of the activatable interface.
 *
 * Any Actor that can be activated by another gameplay object,
 * such as a pressure plate, button, trigger, or manager,
 * should implement this interface.
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UActivatableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Gameplay interface for objects that can be activated, deactivated, or toggled.
 *
 * Examples:
 * - Door
 * - Elevator
 * - Moving platform
 * - Light
 * - Trap
 */
class NETWOKING_API IActivatableInterface
{
	GENERATED_BODY()

public:

#pragma region Activation API

	/** Activates this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Activation")
	void Activate(AActor* InstigatorActor);

	/** Deactivates this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Activation")
	void Deactivate(AActor* InstigatorActor);

	/** Toggles this object between active and inactive states. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Activation")
	void Toggle(AActor* InstigatorActor);

#pragma endregion
};
