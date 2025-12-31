// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterState.h"
#include "FallState.generated.h"

/**
 * 
 */
UCLASS()
class MGP_2425_API UFallState : public UCharacterState
{
	GENERATED_BODY()
public:
	virtual void EnterState() override;
	virtual void StartJump() override;
	virtual void HandleState() override;
	virtual void Move(const FInputActionValue& Value) override;

};
