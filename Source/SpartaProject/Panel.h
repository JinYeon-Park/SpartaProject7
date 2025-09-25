// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Panel.generated.h"

UCLASS()
class SPARTAPROJECT_API APanel : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APanel();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere, Category = "Move")
	float MoveSpeed;
	FVector StartLocation;
	UPROPERTY(EditAnywhere, Category = "Move")
	FVector MoveDistance;
	UPROPERTY(EditAnyWhere, Category = "Move")
	FVector MoveDirection;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
