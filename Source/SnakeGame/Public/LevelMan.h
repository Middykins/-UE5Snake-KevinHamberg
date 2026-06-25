// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelMan.generated.h"

class AFloorA;
class AWallA;
class ASnakeGameState;

UCLASS()
class SNAKEGAME_API ALevelMan : public AActor
{
	GENERATED_BODY()
	
public:	
	ALevelMan();

protected:
	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintCallable, Category = "Level/Floor")
	void GenerateLevel();

	UFUNCTION(BlueprintCallable, Category = "Level/Wall")
	void SpawnLevelWalls();

	UFUNCTION(BlueprintCallable, Category = "Level/Difficulty")
	void GenerateDifficultyWalls();

	UFUNCTION(BlueprintCallable, Category = "Level/Difficulty")
	void OnPlaceholderWallDestroyed(AActor* DestroyedActor);

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level/Floor", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AFloorA> FloorActorClass;

	AFloorA* FloorActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level/Wall", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWallA> WallActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level/Wall(Placeholder)", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWallA> WallPlaceholderActorClass;

	AWallA* WallActor;

	AWallA* WallPlaceholderActor;

	ASnakeGameState* GameState;
	
	TArray<FVector> StageWallLocations;

	UFUNCTION(BlueprintCallable, Category = "Level/Difficulty")
	void DifficultyWallPotentialLocations();
};
