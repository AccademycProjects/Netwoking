#include "Delivery/Public/PressurePlate.h"

#include "Delivery/Public/ActivatableInterface.h"
#include "Components/BoxComponent.h"
#include <Components/StaticMeshComponent.h>
#include "Net/UnrealNetwork.h"

#pragma region Constructor

APressurePlate::APressurePlate()
{
	bReplicates = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	PlateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlateMesh"));
	PlateMesh->SetupAttachment(SceneRoot);
	PlateMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(SceneRoot);
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerBox->SetGenerateOverlapEvents(true);
}

#pragma endregion

#pragma region Unreal Events

void APressurePlate::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &APressurePlate::OnTriggerBeginOverlap);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &APressurePlate::OnTriggerEndOverlap);
}

void APressurePlate::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APressurePlate, bIsPressed);
}

#pragma endregion

#pragma region Overlap Events

void APressurePlate::OnTriggerBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!HasAuthority())
	{
		return;
	}

	if (!IsValidPressingActor(OtherActor))
	{
		return;
	}

	CurrentValidOverlaps++;

	RefreshPressedState();
}

void APressurePlate::OnTriggerEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!HasAuthority())
	{
		return;
	}

	if (!IsValidPressingActor(OtherActor))
	{
		return;
	}

	CurrentValidOverlaps = FMath::Max(0, CurrentValidOverlaps - 1);

	RefreshPressedState();
}

#pragma endregion

#pragma region Pressure Plate Logic

bool APressurePlate::IsValidPressingActor(AActor* Actor) const
{
	if (!IsValid(Actor))
	{
		return false;
	}

	if (!ValidActorClass)
	{
		return true;
	}

	return Actor->IsA(ValidActorClass);
}

void APressurePlate::RefreshPressedState()
{
	const bool bShouldBePressed = CurrentValidOverlaps > 0;

	SetPressed(bShouldBePressed);
}

void APressurePlate::SetPressed(bool bNewIsPressed)
{
	if (bIsPressed == bNewIsPressed)
	{
		return;
	}

	bIsPressed = bNewIsPressed;

	if (bIsPressed)
	{
		ActivateTargets();
	}
	else
	{
		DeactivateTargets();
	}

	OnRep_IsPressed();
}

void APressurePlate::OnRep_IsPressed()
{
	// Visual feedback can be added here.
	// Example: lower the plate mesh when pressed.
}

#pragma endregion

#pragma region Activation

void APressurePlate::ActivateTargets()
{
	for (AActor* TargetActor : TargetActors)
	{
		if (!IsValid(TargetActor))
		{
			continue;
		}

		if (TargetActor->GetClass()->ImplementsInterface(UActivatableInterface::StaticClass()))
		{
			IActivatableInterface::Execute_Activate(TargetActor, this);
		}
	}
}

void APressurePlate::DeactivateTargets()
{
	for (AActor* TargetActor : TargetActors)
	{
		if (!IsValid(TargetActor))
		{
			continue;
		}

		if (TargetActor->GetClass()->ImplementsInterface(UActivatableInterface::StaticClass()))
		{
			IActivatableInterface::Execute_Deactivate(TargetActor, this);
		}
	}
}

#pragma endregion
