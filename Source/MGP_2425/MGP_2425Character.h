// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "IdleState.h"
#include "RunState.h"
#include "FallState.h"
#include "JumpState.h"
#include "CrouchState.h"
#include "CrouchFwd.h"
#include "MGP_2425Character.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UIdleState; 
class URunState;
class UJumpState;
class UCrouchState;
class UCrouchFwd;


DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AMGP_2425Character : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

public:
	AMGP_2425Character();
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	/** Crouch Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* CrouchAction;
protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for jump input */
	void StartJump(const FInputActionValue& Value);
	void StopJump(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called for Crouch input */
	void StartCrouch();
	void StopCrouch();

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay();

	virtual void Tick(float DeltaTime) override;

	UCharacterState* CurrentState;
public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	//References to animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* IdleAnimation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* RunningAnimation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* JumpingAnimation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* FallingAnimation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* CrouchIdleAnimation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* CrouchWalkAnimation;

	void UpdateAnimation(UAnimationAsset* animation);

	//Idle State for the player
	/*UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* IdleState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* RunState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* JumpState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* FallState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* CrouchIdleState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = States)
	class UCharacterState* CrouchWalkState;*/
	// moved forward declaration up and removed blueprint
	UIdleState* IdleState;
	URunState* RunState;
	UJumpState* JumpState;
	UFallState* FallState;
	UCrouchState* CrouchIdleState;
	UCrouchFwd* CrouchWalkState;

	//State management
	void SetState(UCharacterState* NewState);
	UCharacterState* GetCurrentState() const;
};

