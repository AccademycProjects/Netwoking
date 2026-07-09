#include "Delivery/Public/NetworkSplineElevator.h"

#include "Delivery/Public/SplinePathActor.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

#pragma region Constructor

ANetworkSplineElevator::ANetworkSplineElevator()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
	SetReplicateMovement(true);

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	SetRootComponent(PlatformMesh);

	PlatformMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PlatformMesh->SetMobility(EComponentMobility::Movable);
}

#pragma endregion

#pragma region Unreal Events

void ANetworkSplineElevator::BeginPlay()
{
	Super::BeginPlay();

	bIsActive = bStartActive;

	const float PathLength = GetPathLengthSafe();

	CurrentDistanceOnSpline = bIsActive ? PathLength : 0.0f;
	TargetDistanceOnSpline = CurrentDistanceOnSpline;

	ApplySplineTransform(CurrentDistanceOnSpline);

	if (bDisableTickWhenIdle)
	{
		SetActorTickEnabled(false);
	}
}

void ANetworkSplineElevator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!HasAuthority())
	{
		return;
	}

	MoveAlongSpline(DeltaTime);
}

void ANetworkSplineElevator::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANetworkSplineElevator, bIsActive);
}

#pragma endregion

#pragma region Activatable Interface

void ANetworkSplineElevator::Activate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetElevatorActive(true);
}

void ANetworkSplineElevator::Deactivate_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetElevatorActive(false);
}

void ANetworkSplineElevator::Toggle_Implementation(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	SetElevatorActive(!bIsActive);
}

#pragma endregion

#pragma region Elevator Logic

void ANetworkSplineElevator::SetElevatorActive(bool bNewIsActive)
{
	bIsActive = bNewIsActive;

	const float PathLength = GetPathLengthSafe();
	TargetDistanceOnSpline = bIsActive ? PathLength : 0.0f;

	if (bDisableTickWhenIdle)
	{
		SetActorTickEnabled(true);
	}
}

void ANetworkSplineElevator::MoveAlongSpline(float DeltaTime)
{
	if (!PathActor)
	{
		return;
	}

	if (HasReachedTarget())
	{
		CurrentDistanceOnSpline = TargetDistanceOnSpline;
		ApplySplineTransform(CurrentDistanceOnSpline);

		if (bDisableTickWhenIdle)
		{
			SetActorTickEnabled(false);
		}

		return;
	}

	const float Direction = TargetDistanceOnSpline > CurrentDistanceOnSpline ? 1.0f : -1.0f;
	const float DeltaDistance = MovementSpeed * DeltaTime * Direction;

	CurrentDistanceOnSpline += DeltaDistance;

	if (Direction > 0.0f)
	{
		CurrentDistanceOnSpline = FMath::Min(CurrentDistanceOnSpline, TargetDistanceOnSpline);
	}
	else
	{
		CurrentDistanceOnSpline = FMath::Max(CurrentDistanceOnSpline, TargetDistanceOnSpline);
	}

	ApplySplineTransform(CurrentDistanceOnSpline);
}

void ANetworkSplineElevator::ApplySplineTransform(float Distance)
{
	USplineComponent* PathSpline = GetPathSpline();

	if (!PathSpline)
	{
		return;
	}

	const FVector NewLocation = PathSpline->GetLocationAtDistanceAlongSpline(
		Distance,
		ESplineCoordinateSpace::World
	);

	FRotator NewRotation = GetActorRotation();

	if (!bKeepWorldUpright)
	{
		NewRotation = PathSpline->GetRotationAtDistanceAlongSpline(
			Distance,
			ESplineCoordinateSpace::World
		);
	}
	else
	{
		NewRotation = FRotator(0.0f, GetActorRotation().Yaw, 0.0f);
	}

	SetActorLocationAndRotation(NewLocation, NewRotation);
}

USplineComponent* ANetworkSplineElevator::GetPathSpline() const
{
	if (!PathActor)
	{
		return nullptr;
	}

	return PathActor->GetSpline();
}

float ANetworkSplineElevator::GetPathLengthSafe() const
{
	USplineComponent* PathSpline = GetPathSpline();

	if (!PathSpline)
	{
		return 0.0f;
	}

	return PathSpline->GetSplineLength();
}

bool ANetworkSplineElevator::HasReachedTarget() const
{
	return FMath::IsNearlyEqual(CurrentDistanceOnSpline, TargetDistanceOnSpline, 1.0f);
}

#pragma endregion
