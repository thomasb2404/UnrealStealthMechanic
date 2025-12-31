// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "InputActionValue.h"
#include "CharacterState.generated.h"

/**
 * 
 */
class AMGP_2425Character;
class AEnemy;
UCLASS(Abstract, Blueprintable)

class MGP_2425_API UCharacterState : public UObject
{
	GENERATED_BODY()

protected:
	//Reference so character functionality can be called
	UPROPERTY()
	AMGP_2425Character* Character;
	AEnemy* Enemy;
public:
	//Getter for the character
	void SetCharacter(AMGP_2425Character* CharacterOwner);
	void SetCharacter(AEnemy* CharacterOwner);

	//Allow for unique behaviour when enter and exit state
	virtual void EnterState();
	virtual void ExitState();

	//All character functions
	virtual void Move(const FInputActionValue& Value);
	virtual void AIMove(FVector Value);
	virtual void StartJump();
	virtual void StopJump();

	//Update and handle states
	virtual void UpdateState(float DeltaTime);
	virtual void HandleState();
};
