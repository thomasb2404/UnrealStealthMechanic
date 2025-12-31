// Copyright Epic Games, Inc. All Rights Reserved.

#include "MGP_2425Character.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AMGP_2425Character

AMGP_2425Character::AMGP_2425Character()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 95.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	////Create and attach the Idle state
	IdleState = CreateDefaultSubobject<UIdleState>(TEXT("IdleState"));
	RunState = CreateDefaultSubobject<URunState>(TEXT("RunState"));
	JumpState = CreateDefaultSubobject<UJumpState>(TEXT("JumpState"));
	FallState = CreateDefaultSubobject<UFallState>(TEXT("FallState"));
	CrouchIdleState = CreateDefaultSubobject<UCrouchState>(TEXT("CrouchState"));
	CrouchWalkState = CreateDefaultSubobject<UCrouchFwd>(TEXT("CrouchWalkState"));

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AMGP_2425Character::BeginPlay()
{

	// Call the base class  
	Super::BeginPlay();
	
	//give the state a reference to the character 
	IdleState->SetCharacter(this);
	RunState->SetCharacter(this);
	JumpState->SetCharacter(this);
	FallState->SetCharacter(this);
	CrouchIdleState->SetCharacter(this);
	CrouchWalkState->SetCharacter(this);

	//Set initial state to idle
	SetState(IdleState);
}

void AMGP_2425Character::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// update the players state
	CurrentState->UpdateState(DeltaSeconds);
	// update the state functionality
	CurrentState->HandleState();
	//UpdateCharacter();
}

//////////////////////////////////////////////////////////////////////////
// Input

void AMGP_2425Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AMGP_2425Character::StartJump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMGP_2425Character::StopJump);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMGP_2425Character::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMGP_2425Character::Look);

		//Crouching
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &AMGP_2425Character::StartCrouch);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AMGP_2425Character::StopCrouch);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}

	
}

void AMGP_2425Character::UpdateAnimation(UAnimationAsset* animation)
{
	//are we playing this animation
	if (GetMesh()->AnimationData.AnimToPlay != animation)
	{
		GetMesh()->PlayAnimation(animation, true);
	}
}

void AMGP_2425Character::SetState(UCharacterState* NewState)
{
	//Adjust the state
	CurrentState = NewState;
	CurrentState->EnterState();
}

UCharacterState* AMGP_2425Character::GetCurrentState() const
{
	return CurrentState;
}

void AMGP_2425Character::Move(const FInputActionValue& Value)
{
	if (CurrentState)
	{
		CurrentState->Move(Value);
	}
}

void AMGP_2425Character::StartJump(const FInputActionValue& Value)
{
	if (CurrentState)
	{
		//jump the player
		CurrentState->StartJump();
	}
}

void AMGP_2425Character::StopJump(const FInputActionValue& Value)
{
	if (CurrentState)
	{
		//jump the player
		StopJumping();
	}
}

void AMGP_2425Character::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AMGP_2425Character::StartCrouch()
{
	SetState(CrouchIdleState);
}

void AMGP_2425Character::StopCrouch()
{
	CurrentState->ExitState();
}
