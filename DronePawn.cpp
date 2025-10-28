#include "DronePawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

ADronePawn::ADronePawn() {
    PrimaryActorTick.bCanEverTick = true;

    // Movement
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void ADronePawn::BeginPlay() {
    Super::BeginPlay();
}

void ADronePawn::Tick(float DeltaTime) {
    AddActorLocalOffset(CurrentVelocity * DeltaTime, true);
}

void ADronePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    PlayerInputComponent->BindAxis("MoveForward", this, &ADronePawn::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ADronePawn::MoveRight);
    PlayerInputComponent->BindAxis("MoveUp", this, &ADronePawn::MoveUp);
    PlayerInputComponent->BindAxis("Turn", this, &ADronePawn::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ADronePawn::LookUp);
}

void ADronePawn::MoveForward(float Value) { CurrentVelocity.X = Value * 300.f; }
void ADronePawn::MoveRight(float Value)   { CurrentVelocity.Y = Value * 300.f; }
void ADronePawn::MoveUp(float Value)      { CurrentVelocity.Z = Value * 300.f; }
void ADronePawn::Turn(float Value)        { AddActorLocalRotation(FRotator(0, Value * 2.f, 0)); }
void ADronePawn::LookUp(float Value)      { AddActorLocalRotation(FRotator(Value * 2.f, 0, 0)); }
