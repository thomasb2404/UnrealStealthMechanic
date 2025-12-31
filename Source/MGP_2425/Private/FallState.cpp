// Fill out your copyright notice in the Description page of Project Settings.

#include "FalLState.h"
#include "MGP_2425/MGP_2425Character.h"

//When we enter the state play the fall animaiton
void UFallState::EnterState()
{
	if (Character)
	{
		UE_LOG(LogTemp, Warning, TEXT("Falling!"));
		//Play fall animation
		Character->UpdateAnimation(Character->FallingAnimation);
	}
}

void UFallState::StartJump()
{
	if (Character)
	{
		Character->Jump();
	}
}

void UFallState::HandleState()
{
	if (Character)
	{
		//Get the velocity of the player
		const FVector PlayerVelocity = Character->GetVelocity();

		if (PlayerVelocity.Z >= 0) //must be on ground
		{
			if (FMath::Abs(PlayerVelocity.X) > 0.1 || FMath::Abs(PlayerVelocity.Y) > 0.1) //must be running
			{
				//Switch to jump state
				Character->SetState(Character->RunState);
			}
			else if (FMath::Abs(PlayerVelocity.X) < 0.1 || FMath::Abs(PlayerVelocity.Y) < 0.1) //must be idle
			{
				//Switch to idle state
				Character->SetState(Character->IdleState);
			}
		}
	}
}

void UFallState::Move(const FInputActionValue& Value)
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
