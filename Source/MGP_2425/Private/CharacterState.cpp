// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterState.h"
#include "Enemy.h"
#include "MGP_2425/MGP_2425Character.h"

void UCharacterState::SetCharacter(AMGP_2425Character* CharacterOwner)
{
	Character = CharacterOwner;
}
void UCharacterState::SetCharacter(AEnemy* CharacterOwner)
{
	Enemy = CharacterOwner;
}
void UCharacterState::EnterState(){}
void UCharacterState::ExitState() {}
void UCharacterState::Move(const FInputActionValue& Value) {}
void UCharacterState::AIMove(FVector Value) {}
void UCharacterState::StartJump() {}
void UCharacterState::StopJump() {}
void UCharacterState::UpdateState(float DeltaTime) {}
void UCharacterState::HandleState() {}
void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) { }

