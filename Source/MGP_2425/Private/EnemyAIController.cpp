// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "NavigationSystem.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MGP_2425/MGP_2425Character.h"

AEnemyAIController::AEnemyAIController(FObjectInitializer const& ObjectInitializer)
{
	SetupPerceptionSystem();
}

void AEnemyAIController::RandomMovement()
{
	if (!PlayerDetected)
	{
		if (myNavSystem != nullptr) //check navigation system exists
		{
			if (GetPawn() != nullptr) //check pawn exists
			{
				FNavLocation Result;
				if (myNavSystem->GetRandomReachablePointInRadius(GetPawn()->GetActorLocation(), SearchRadius, Result)) //find a random navigatable point in the nav bounds
				{
					MoveToLocation(Result); //move pawn to new location
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("NO PAWN FOUND!"));
				}
			}
		}
	}
}

void AEnemyAIController::FollowPlayer()
{
	ACharacter* Player = Cast<ACharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (Player && FollowingPlayer)
	{
		UE_LOG(LogTemp, Warning, TEXT("FollowingPlayer"));
		MoveToActor(Player);
	}
	else
	{
		GetWorldTimerManager().ClearTimer(FollowPlayerHandler);
		RandomMovement();
	}
}

float AEnemyAIController::DetectionProgress()
{
	return DetectionCount / DetectionTime;
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	SetPawn(InPawn);
	myNavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem()); //find navigation component from scene
}

void AEnemyAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	
	/*Starts a timer before calling random movement
	Timer duration is controlled by WaitTime variable*/
	GetWorldTimerManager().SetTimer(PatrolPauseTimer, this, &AEnemyAIController::RandomMovement, WaitTime, false); 
}

void AEnemyAIController::SetupPerceptionSystem()
{
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config")); //Create sight perception system 
	if (SightConfig)
	{
		SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception Component"))); //create and store perception component

		SightConfig->SightRadius = 500.0f; //radius player can be spotted in
		SightConfig->LoseSightRadius = SightConfig->SightRadius + 25.f; //When sight of the player will be lost
		SightConfig->PeripheralVisionAngleDegrees = 90.f; //field of view
		SightConfig->SetMaxAge(5.f); //time it takes to forget percieved stimulus 
		SightConfig->AutoSuccessRangeFromLastSeenLocation = 520.f; //how close the player must be to last stimulus source to continue being seen
		//Type of stimulus to be detected
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

		GetPerceptionComponent()->SetDominantSense(*SightConfig->GetSenseImplementation()); //set sight as main sense to be used
		GetPerceptionComponent()->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetDetected); //call OnTarget Detected when player is spotted
		GetPerceptionComponent()->ConfigureSense(*SightConfig); //configure perception system

		//setup stimulus source 
		StimulusSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimulusSource"));
		if (StimulusSource)
		{
			StimulusSource->RegisterForSense(TSubclassOf<UAISense_Sight>());
			StimulusSource->RegisterWithPerceptionSystem();
		}
	}
}

void AEnemyAIController::OnTargetDetected(AActor* Actor, FAIStimulus const Stimulus)
{
	if (auto* const Player = Cast<AMGP_2425Character>(Actor)) //if detected is player
	{
		if (Stimulus.WasSuccessfullySensed()) //if stimuli (player) was detected 
		{
			PlayerDetected = true;
			FollowingPlayer = true;

			//Start detection timer
			GetWorldTimerManager().SetTimer(DetectionTimer, this, &AEnemyAIController::UpdateDetectionCount, 1.f, true);
		}
		else 
		{
			PlayerDetected = false;
			FollowingPlayer = false;

			//Reset Detection timer
			GetWorldTimerManager().ClearTimer(DetectionTimer);
			DetectionCount = 0;
		}
	}
}

void AEnemyAIController::UpdateDetectionCount()
{
	//Check if player is crouching
	AMGP_2425Character* Player = Cast<AMGP_2425Character>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if(Player)
	{
		//Checks if crouching and adds modifier
		if (!isCrouched && (Player->GetCurrentState() == Player->CrouchIdleState || Player->GetCurrentState() == Player->CrouchWalkState))
		{
			DetectionTime = DetectionTime * CrouchModifier;
			isCrouched = true;
		}
		else if (isCrouched && (Player->GetCurrentState() != Player->CrouchIdleState || Player->GetCurrentState() != Player->CrouchWalkState))
		{
			DetectionTime = BaseDetectionTime;
			isCrouched = false;
		}
	}
	
	DetectionCount++;
	if (DetectionCount >= DetectionTime)
	{
		GetWorldTimerManager().ClearTimer(DetectionTimer);

		GetWorldTimerManager().SetTimer(FollowPlayerHandler, this, &AEnemyAIController::FollowPlayer, 1.f, true);
	}
}
