// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaPawn.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

// Sets default values
ASpartaPawn::ASpartaPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	SetRootComponent(CapsuleComp);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(RootComponent);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp);
	CameraComp->bUsePawnControlRotation = false;

	MoveSpeed = 600.0f;



}

// Called when the game starts or when spawned
void ASpartaPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ASpartaPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ASpartaPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASpartaPawn::Move);
		}
		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASpartaPawn::Look);
		}
	}
}

void ASpartaPawn::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (!Input.IsNearlyZero())
	{
		FVector Forward = GetActorForwardVector();
		FVector Right = GetActorRightVector();
		AddActorLocalOffset(((Forward * Input.X) + (Right * Input.Y)) * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
		UE_LOG(LogTemp, Warning, TEXT("Move Input: %s"), *Input.ToString());
	}
}

void ASpartaPawn::Look(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (!Input.IsNearlyZero())
	{
		FRotator Rotation = GetActorRotation();
		Rotation.Yaw += Input.X;
		SetActorRotation(Rotation);

		FRotator ArmRotation = SpringArmComp->GetRelativeRotation();
		ArmRotation.Pitch = FMath::Clamp(ArmRotation.Pitch + Input.Y, -80.0f, 80.0f);
		SpringArmComp->SetRelativeRotation(ArmRotation);
		UE_LOG(LogTemp, Warning, TEXT("Look Input: %s"), *Input.ToString());
	}
}
