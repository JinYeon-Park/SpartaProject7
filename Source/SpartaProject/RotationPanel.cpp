// Fill out your copyright notice in the Description page of Project Settings.


#include "RotationPanel.h"

// Sets default values
ARotationPanel::ARotationPanel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	SetRootComponent(StaticMeshComp);

	RotationSpeed = 50.0f;
	RotationVector = FVector(0.0f, 1.0f, 0.0f);
}

// Called when the game starts or when spawned
void ARotationPanel::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARotationPanel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(RotationVector.X * RotationSpeed * DeltaTime, RotationVector.Y * RotationSpeed * DeltaTime, RotationVector.Z * RotationSpeed * DeltaTime));
	}
}

