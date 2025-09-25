// Fill out your copyright notice in the Description page of Project Settings.


#include "Panel.h"

// Sets default values
APanel::APanel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	//SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	SetRootComponent(StaticMeshComp);
	
	MoveSpeed = 200.0f;
	MoveDistance = FVector(0.0, 1000.0, 0.0);
	MoveDirection = FVector(0.0, 1.0, 0.0);
}

// Called when the game starts or when spawned
void APanel::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	
}

// Called every frame
void APanel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(MoveSpeed))
	{
		FVector CurrentLocation = GetActorLocation();

		CurrentLocation += MoveDirection * FVector(MoveSpeed * DeltaTime, MoveSpeed * DeltaTime, MoveSpeed * DeltaTime);
		
		if ((CurrentLocation - StartLocation).Size() >= MoveDistance.Size())
		{
			MoveDirection *= -1.0f;
		}

		SetActorLocation(CurrentLocation);
	}
	
}

