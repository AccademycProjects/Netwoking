#include "Delivery/Public/NetworkHingedDoor.h"

#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

#pragma region Constructor

ANetworkHingedDoor::ANetworkHingedDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
	SetReplicateMovement(true);

	HingeRoot = CreateDefaultSubobject<USceneComponent>(TEXT("HingeRoot"));
	SetRootComponent(HingeRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(HingeRoot);
	DoorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	DoorMesh->SetMobility(EComponentMobility::Movable);
}

#pragma endregion

#pragma region Unreal Events

void ANetworkHingedDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedRotation = GetActorRotation();

	bIsOpen = bStartOpen;
	RefreshTargetRotation();

	SetActorRotation(TargetRotation);

	if (bDisableTickWhenIdle)
	{
		SetActorTickEnabled(false);
	}
}

void ANetworkHingedDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!HasAuthority())
	{
		return;
	}

	RotateDoor(DeltaTime);
}

void ANetworkHingedDoor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANetworkHingedDoor, bIsOpen);
}

#pragma endregion

#pragma region Activatable Interface

void ANetworkHingedDoor::Activate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetDoorOpen(true);
}

void ANetworkHingedDoor::Deactivate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetDoorOpen(false);
}

void ANetworkHingedDoor::Toggle_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetDoorOpen(!bIsOpen);
}

#pragma endregion

#pragma region Door Logic

void ANetworkHingedDoor::SetDoorOpen(bool bNewIsOpen)
{
	if (bIsOpen == bNewIsOpen)
	{
		return;
	}

	bIsOpen = bNewIsOpen;
	RefreshTargetRotation();

	if (bDisableTickWhenIdle)
	{
		SetActorTickEnabled(true);
	}
}

void ANetworkHingedDoor::RefreshTargetRotation()
{
	TargetRotation = ClosedRotation;

	if (bIsOpen)
	{
		TargetRotation.Yaw += OpenAngle;
	}
}

void ANetworkHingedDoor::RotateDoor(float DeltaTime)
{
	if (HasReachedTargetRotation())
	{
		SetActorRotation(TargetRotation);

		if (bDisableTickWhenIdle)
		{
			SetActorTickEnabled(false);
		}

		return;
	}

	const FRotator CurrentRotation = GetActorRotation();

	const FRotator NewRotation = FMath::RInterpConstantTo(
		CurrentRotation,
		TargetRotation,
		DeltaTime,
		RotationSpeed
	);

	SetActorRotation(NewRotation);
}

bool ANetworkHingedDoor::HasReachedTargetRotation() const
{
	const FRotator CurrentRotation = GetActorRotation();

	return CurrentRotation.Equals(TargetRotation, 0.5f);
}

#pragma endregion
