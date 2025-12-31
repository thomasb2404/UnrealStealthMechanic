// Fill out your copyright notice in the Description page of Project Settings.

#include "JumpState.h"
#include "MGP_2425/MGP_2425Character.h"

//When we enter the state play the jump animation
void UJumpState::EnterState()
{
	if (Character)
	{
		//Play jump animation
		Character->UpdateAnimation(Character->JumpingAnimation);
	}
}

void UJumpState::StartJump()
{
	if (Character)
	{
		Character->Jump();
	}
}

void UJumpState::HandleState()
{
	if (Character)
	{
		//Get the velocity of the player
		const FVector PlayerVelocity = Character->GetVelocity();

		if (PlayerVelocity.Z < 0) //if falling
		{
			Character->SetState(Character->FallState);
		}
	}
}

void UJumpState::Move(const FInputActionValue& Value)
{
	if (Character)
	{
		// input is a Vector2D
		FVector2D MovementVector = Value.Get<FVector2D>();

		if (Character->GetController() != nullptr)
		{
			// find out which way is forward
			const FRotator Rotation = Character->GetController()->GetControlRotation();
			const FRotator YawRotation(0, Rotation.Yaw, 0);

			// get forward vector
			const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

			// get right vector 
			const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

			// add movement 
			Character->AddMovementInput(ForwardDirection, MovementVector.Y);
			Character->AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}
