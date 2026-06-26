// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Materials/MaterialInterface.h"
#include "SnakePawn.generated.h"

class ASnakeSegmentA;
class ASnakeGameState;
class ASnakeGameMode;
class ASnakeFoodActor;


UENUM(BlueprintType)
enum class EDirectionSnake : uint8
{
	Up = 0,
	Left = 1,
	Down = 2,
	Right = 3
};


USTRUCT(BlueprintType)
struct FSnakeSegment
{
	GENERATED_BODY()

	FVector Position;

	FRotator Rotation;
};


UCLASS()
class SNAKEGAME_API ASnakePawn : public APawn
{
	GENERATED_BODY()

public:
	ASnakePawn();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	

	EDirectionSnake CurrentDirection = EDirectionSnake::Up;
	EDirectionSnake NextDirection = EDirectionSnake::Up;
	
	TArray<ASnakeSegmentA*> GetSegmentActors() const;
	float GetStepTime() const;
	

	FVector GetDirectionVector(EDirectionSnake Direction) const;
	FRotator GetDirectionRotation(EDirectionSnake Direction) const;
	
	void Grow();


protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UCameraComponent* CameraComponent;
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake|Config")
	int32 SegmentLength = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake|Config")
	TSubclassOf<ASnakeSegmentA> SegmentActorClass;
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Config")
	float GridCellSize = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Config")
	float StepTime = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Config")
	float RotationSpeed = 8.f;
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* TurnActionP1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* TurnActionP2;
	

	TArray<FSnakeSegment> SnakeSegments;

	TArray<ASnakeSegmentA*> SnakeSegmentActors;

	TArray<FVector> SegmentTargetPositions;

	FVector TargetPosition = FVector::ZeroVector;

	FRotator TargetRotation = FRotator::ZeroRotator;

	float ElapsedTime = 0.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake|Player")
	int32 PlayerIndex = 0;

	UFUNCTION(BlueprintCallable, Category = "Snake|Food")
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	
	ASnakeGameState* GameState;
	ASnakeGameMode* GameMode;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake|Material")
	UMaterialInterface* P2Mat;

private:

	void SetupInput();
	void InitializeSegments();
	void InitializeMovement();
	

	void HandleStepTick();
	void UpdateHeadMovement(float DeltaTime);
	void UpdateDifficultyOptions();
	

	void UpdateSegmentPositions(float DeltaTime);
	void UpdateSegmentRotations(float DeltaTime);
	

	void TurnP1(const FInputActionValue& Value);
	void TurnP2(const FInputActionValue& Value);


	void Die();

	void CheckMultiplayer();
	
	int JumpTick = -1;
};