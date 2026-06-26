// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/GameState.h"
#include "Engine/DataTable.h"
#include "SnakeDataTable.h"
#include "SnakeGameState.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnFoodEaten, AActor*, int32);

DECLARE_MULTICAST_DELEGATE(FOnDifficultyChanged);

class ASnakeGameMode;

UCLASS()
class SNAKEGAME_API ASnakeGameState : public AGameState
{
	GENERATED_BODY()
	
public:
	ASnakeGameState();

	virtual	void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game/Score")
	int32 Score;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game/Score")
	int32 ScoreP1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game/Score")
	int32 ScoreP2;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game/Difficulty")
	int32 CurrentStage = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game/Score")
	int32 FoodEaten = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Game/Stats")
	int32 FoodDefaultScore = 10;
	
	UFUNCTION(BlueprintCallable, Category = "Game/Score")
	void AddScore(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Game/Event")
	void OnFoodEaten_Event(AActor* Food, int32 Player);

	UFUNCTION(BlueprintCallable, Category = "Game/Score")
	int32 GetScore(int32 Player);
	
	FOnFoodEaten OnFoodEaten;

	FOnDifficultyChanged OnDifficultyChanged;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	UDataTable* SnakeDataTable;

	bool GetStageConfig(int32 Stage, FSnakeDataTable& OutConfig) const;

private:
	ASnakeGameMode* Gamemode;
};
