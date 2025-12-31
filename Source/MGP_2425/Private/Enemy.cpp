// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "EnemyAIController.h"
#include "DetectionProgressWidget.h"
#include "Components/WidgetComponent.h"

// Sets default values
AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	//Initialise widget component
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("DetectionProgress"));
	if (WidgetComponent)
	{
		//Set up widget component 
		WidgetComponent->SetupAttachment(RootComponent);
		WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
		WidgetComponent->SetRelativeLocation(WidgetLocation);
		WidgetComponent->SetDrawSize(DrawSize);
		//Assign progress bar to widget 
		static ConstructorHelpers::FClassFinder<UUserWidget> WidgetClass{ TEXT("/Game/AI/UI/BP_DetectionBar") };
		if (WidgetClass.Succeeded())
		{
			WidgetComponent->SetWidgetClass((WidgetClass.Class));
		}
	}
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//get the progress bar from the widget and update the percentage 
	if (auto const widget = Cast<UDetectionProgressWidget>(WidgetComponent->GetUserWidgetObject()))
	{
		widget->SetBarValuePercent(GetCurrentDetection());
	}
}

//Get reference to Detection progress from AI controller
float AEnemy::GetCurrentDetection()
{
	float temp = Cast <AEnemyAIController>(GetController())->DetectionProgress();
	return temp;
}

// Start random movement on play 
void AEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (Cast<AEnemyAIController>(GetController()))
	{
		Cast<AEnemyAIController>(GetController())->RandomMovement();
	}
}



