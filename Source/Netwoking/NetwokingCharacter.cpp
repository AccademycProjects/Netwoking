// Copyright Epic Games, Inc. All Rights Reserved.

#include "NetwokingCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h"
#include "Netwoking.h"

#pragma region Constructor

ANetwokingCharacter::ANetwokingCharacter()
{
	// Characters are replicated by default in multiplayer gameplay.
	bReplicates = true;

	// Set size for collision capsule.
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// Do not rotate the character when the controller rotates.
	// Controller rotation is used only for the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement.
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Default movement values.
	// The walk speed can still be changed from the Character Blueprint.
	GetCharacterMovement()->JumpZVelocity = 500.0f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom.
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create the follow camera.
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

#pragma endregion

#pragma region Unreal Events

void ANetwokingCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Cache the initial walk speed from the Movement Component.
	// This allows the Blueprint to define the real walk speed without duplicating variables.
	CachedWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;

	ApplySprintState();
}

void ANetwokingCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jump.
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ANetwokingCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ANetwokingCharacter::DoJumpEnd);

		// Movement.
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANetwokingCharacter::Move);

		// Look.
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ANetwokingCharacter::Look);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ANetwokingCharacter::Look);

		// Sprint.
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ANetwokingCharacter::SprintStart);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ANetwokingCharacter::SprintEnd);
	}
	else
	{
		UE_LOG(LogNetwoking, Error, TEXT("'%s' failed to find an Enhanced Input component."), *GetNameSafe(this));
	}
}

void ANetwokingCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANetwokingCharacter, bIsSprinting);
}

#pragma endregion

#pragma region Input Handlers

void ANetwokingCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void ANetwokingCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ANetwokingCharacter::SprintStart()
{
	SetSprinting(true);
}

void ANetwokingCharacter::SprintEnd()
{
	SetSprinting(false);
}

#pragma endregion

#pragma region Movement API

void ANetwokingCharacter::DoMove(float Right, float Forward)
{
	if (GetController() == nullptr)
	{
		return;
	}

	const FRotator Rotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, Forward);
	AddMovementInput(RightDirection, Right);
}

void ANetwokingCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() == nullptr)
	{
		return;
	}

	AddControllerYawInput(Yaw);
	AddControllerPitchInput(Pitch);
}

void ANetwokingCharacter::DoJumpStart()
{
	Jump();
}

void ANetwokingCharacter::DoJumpEnd()
{
	StopJumping();
}

void ANetwokingCharacter::SetSprinting(bool bNewIsSprinting)
{
	// Apply locally first for responsive input on the owning client.
	bIsSprinting = bNewIsSprinting;
	ApplySprintState();

	// Ask the server to apply the authoritative state.
	if (!HasAuthority())
	{
		ServerSetSprinting(bNewIsSprinting);
		return;
	}

	// If already on the server, apply directly.
	ApplySprintState();
}

void ANetwokingCharacter::ApplySprintState()
{
	const float TargetSpeed = bIsSprinting ? SprintSpeed : CachedWalkSpeed;

	GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;
}

void ANetwokingCharacter::ServerSetSprinting_Implementation(bool bNewIsSprinting)
{
	bIsSprinting = bNewIsSprinting;

	ApplySprintState();
}

void ANetwokingCharacter::OnRep_IsSprinting()
{
	ApplySprintState();
}

#pragma endregion
