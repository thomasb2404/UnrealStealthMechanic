// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

class URunState;

UCLASS()
class MGP_2425_API AEnemy : public ACharacter
{
	GENERATED_BODY()
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Sets default values for this character's properties
	AEnemy();
	virtual void Tick(float DeltaTime) override;

	
private:
	//Player Detection Widget
	FVector const WidgetLocation{ 0.f, 0.f, 110.f };
	FVector2D const DrawSize{ 50.f, 50.f };
	float GetCurrentDetection();
	UPROPERTY()
	class UWidgetComponent* WidgetComponent;
};
