// Fill out your copyright notice in the Description page of Project Settings.

#include "CrouchFwd.h"
#include "MGP_2425/MGP_2425Character.h"

//When we enter the state play the fall animaiton
void UCrouchFwd::EnterState()
{
	if (Character)
	{
		//Play fall animation
		Character->UpdateAnimation(Character->CrouchWalkAnimation);
	}
}

void UCrouchFwd::ExitState()
{
	Character->UnCrouch();
	Character->SetState(Character->IdleState);
}

void UCrouchFwd::HandleState()
{
	if (Character)
	{
		const FVector PlayerVelocity = Character->GetVelocity();

		if (FMath::Abs(PlayerVelocity.X) < 0.1 || FMath::Abs(PlayerVelocity.Y) < 0.1) //must be idle
		{
			//Switch to idle state
			Character->SetState(Character->CrouchWalkState);
		}
	}
}

void UCrouchFwd::Move(const FInputActionValue& Value)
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

