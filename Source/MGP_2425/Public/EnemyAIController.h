// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "EnemyAIController.generated.h"

UCLASS()
class MGP_2425_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	explicit AEnemyAIController(FObjectInitializer const& ObjectInitializer);

	class UNavigationSystemV1* myNavSystem;
	void RandomMovement();
	void FollowPlayer();
	float DetectionProgress();

protected:
	void OnPossess(APawn* InPawn) override;
	void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float SearchRadius = 600.0f;
private:
	//Pause Timer
	FTimerHandle PatrolPauseTimer;
	float WaitTime = 3.0f; //pause between patrol

	//AI perception
	class UAISenseConfig_Sight* SightConfig;
	void SetupPerceptionSystem();
	class UAIPerceptionStimuliSourceComponent* StimulusSource;
	float CrouchModifier = 1.5; //how much longer it takes to detect when crouching

	//Detection
	FTimerHandle DetectionTimer;
	float BaseDetectionTime = 5; //how long it takes to detect player (not crouching)
	float DetectionTime = BaseDetectionTime;
	float DetectionCount = 0;
	bool PlayerDetected = false;
	bool isCrouched = false;

	//Folllow Player
	FTimerHandle FollowPlayerHandler;
	bool FollowingPlayer = false;


	UFUNCTION()
	void OnTargetDetected(AActor* Actor, FAIStimulus const Stimulus);
	void UpdateDetectionCount();

};
