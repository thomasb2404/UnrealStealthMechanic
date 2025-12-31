// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterState.h"
#include "IdleState.generated.h"

/**
 * 
 */
UCLASS()
class MGP_2425_API UIdleState : public UCharacterState
{
	GENERATED_BODY()
public:
	virtual void EnterState() override;
	virtual void Move(const FInputActionValue& Value) override;
	virtual void StartJump() override;
	virtual void HandleState() override;
};
