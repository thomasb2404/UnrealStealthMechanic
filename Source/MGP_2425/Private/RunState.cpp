// Fill out your copyright notice in the Description page of Project Settings.


#include "RunState.h"
#include "MGP_2425/MGP_2425Character.h"

//When we enter the state play the run animation
void URunState::EnterState()
{
	if (Character)
	{
		//Play run animation
		Character->UpdateAnimation(Character->RunningAnimation);
	}
}

//Add movement to the player
void URunState::Move(const FInputActionValue& Value)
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

void URunState::StartJump()
{
	if (Character)
	{
		Character->Jump();
	}
}

void URunState::HandleState()
{
	if (Character)
	{
		//Get the velocity of the player
		const FVector PlayerVelocity = Character->GetVelocity();

		if (PlayerVelocity.Z > 0.1) //must be jumping
		{
			//Switch to jump state
			Character->SetState(Character->JumpState);
		}
		else if (PlayerVelocity.Z < 0) //must be falling
		{
			//Switch to jump state
			Character->SetState(Character->FallState);
		}
		else if (FMath::Abs(PlayerVelocity.X) < 0.1 || FMath::Abs(PlayerVelocity.Y) < 0.1) //must be idle
		{
			//Switch to idle state
			Character->SetState(Character->IdleState);
		}
	}
}
