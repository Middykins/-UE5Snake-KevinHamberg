// Fill out your copyright notice in the Description page of Project Settings.


#include "SnakeGameState.h"
#include "SnakeGameMode.h"

ASnakeGameState::ASnakeGameState()
{
	PrimaryActorTick.bCanEverTick = false;
	Score = 0;
}

void ASnakeGameState::BeginPlay()
{
	Super::BeginPlay();
	OnFoodEaten.AddUObject(this, &ASnakeGameState::OnFoodEaten_Event);
	Gamemode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;
}

void ASnakeGameState::AddScore(int32 Points)
{
	FSnakeDataTable Config;
	if (!GetStageConfig(CurrentStage, Config))
	{
		return;
	}

	Score += Points;

	if(Score >= Config.NextStage && CurrentStage < 5)
	{
		CurrentStage++;
		OnDifficultyChanged.Broadcast();
	}
}

void ASnakeGameState::OnFoodEaten_Event(AActor* Food, int32 Player)
{
	FSnakeDataTable Config;
	if (!GetStageConfig(CurrentStage, Config))
	{
		return;
	}
	FoodEaten++;
	if (Gamemode && Gamemode->multiplayerCheck && !Gamemode->versusModeCheck) // In multiplayer co-op mode, both players get points when one of them eats food
	{
		ScoreP1 += Config.SizeUp * 10;
		ScoreP2 += Config.SizeUp * 10;
		AddScore(Config.SizeUp * 10);
	}
	else if (Player == 1) // In single player mode, or in multiplayer battle mode, only the player who ate the food gets points
	{
		ScoreP1 += Config.SizeUp * 10;
	}
	else if (Player == 2) //Same as above but for player 2
	{
		ScoreP2 += Config.SizeUp * 10;
	}
	AddScore(Config.SizeUp * 10); // Add score based on the grow size of the food, for more points when eating bigger food in later stages
}

int32 ASnakeGameState::GetScore(int32 Player) // Returns the score of the specified player, or the total score if Player is not 1 or 2
{
	switch(Player)
	{
	case 1:
		return ScoreP1;
	case 2:
		return ScoreP2;
	default:
		return Score;
	}
}

bool ASnakeGameState::GetStageConfig(int32 Stage, FSnakeDataTable& OutConfig) const
{
	if (!SnakeDataTable)
	{
		UE_LOG(LogTemp, Warning, TEXT("SnakeDataTable is not assigned in SnakeGameState!"));
		return false;
	}

	const FName RowName = FName(*FString::FromInt(Stage));
	const FSnakeDataTable* Row = SnakeDataTable->FindRow<FSnakeDataTable>(
		RowName,
		TEXT("GetStageConfig"),
		true
	);

	if (!Row)
	{
		UE_LOG(LogTemp, Warning, TEXT("Stage %d not found in SnakeDataTable!"), Stage);
		return false;
	}
	OutConfig = *Row;
	return true;
}