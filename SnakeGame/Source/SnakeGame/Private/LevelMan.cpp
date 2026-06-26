// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelMan.h"
#include "FloorA.h"
#include "WallA.h"
#include "SnakeDataTable.h"
#include "SnakeAIController.h"
#include "Kismet/GameplayStatics.h"
#include "SnakeGameState.h"

ALevelMan::ALevelMan()
{
	PrimaryActorTick.bCanEverTick = false;

}
void ALevelMan::BeginPlay()
{
	Super::BeginPlay();
	
	GameState = GetWorld() ? GetWorld()->GetGameState<ASnakeGameState>() : nullptr;

	if(GameState)
	{
		GameState->OnDifficultyChanged.AddUObject(this, &ALevelMan::GenerateDifficultyWalls);
	}
}
void ALevelMan::GenerateLevel()
{

	if (!FloorActor && FloorActorClass)
	{
		FloorActor = GetWorld()->SpawnActor<AFloorA>(
			FloorActorClass,
			FVector(0, 0, -50),
			FRotator::ZeroRotator
		);
	}
	
	SpawnLevelWalls();
	DifficultyWallPotentialLocations();
}

void ALevelMan::SpawnLevelWalls()
{
	if (!WallActor && WallActorClass)
	{

		float HalfGrid = L_SIZE.X / 2.0f;
		float CellSize = 100.0f;
		
		for (int32 X = -20; X <= 20; X++)
		{
			GetWorld()->SpawnActor<AWallA>(
				WallActorClass,
				FVector(X * CellSize, -HalfGrid, 100.0f),
				FRotator(0, 90, 0)
			);
		}
		
		for (int32 X = -20; X <= 20; X++)
		{
			GetWorld()->SpawnActor<AWallA>(
				WallActorClass,
				FVector(X * CellSize, HalfGrid, 100.0f),
				FRotator(0, 90, 0)
			);
		}
		for (int32 Y = -19; Y <= 19; Y++)
		{
			GetWorld()->SpawnActor<AWallA>(
				WallActorClass,
				FVector(-HalfGrid, Y * CellSize, 100.0f),
				FRotator::ZeroRotator
			);
		}
		
		for (int32 Y = -19; Y <= 19; Y++)
		{
			GetWorld()->SpawnActor<AWallA>(
				WallActorClass,
				FVector(HalfGrid, Y * CellSize, 100.0f),
				FRotator::ZeroRotator
			);
		}
	}

}


void ALevelMan::DifficultyWallPotentialLocations()
{
	for (int i = -L_SIZE.X / 2; i <= (L_SIZE.X / 2) - 200; i += 300)
	{
		for (int j = -L_SIZE.Y / 2; j <= (L_SIZE.Y / 2) - 200; j += 300)
		{
			StageWallLocations.Add(FVector(i, j, 100.0f));
		}
	}
	ASnakeAIController* AIController = Cast<ASnakeAIController>(UGameplayStatics::GetActorOfClass(GetWorld(), ASnakeAIController::StaticClass()));
	if (AIController)
	{
		AIController->WallsToOccupiedCells();
	}
}

void ALevelMan::GenerateDifficultyWalls()
{
	FSnakeDataTable Config;
	if (!GameState || !GameState->GetStageConfig(GameState->CurrentStage, Config))
	{
		return;
	}
	if (StageWallLocations.Num() < Config.ExtraWalls)
	{
		return;
	}
	

	for(int i = 0; i < Config.ExtraWalls; i++)
	{
		int32 RandomIndex = FMath::RandRange(0, StageWallLocations.Num() - 1);
		FVector WallLocation = StageWallLocations[RandomIndex];
		AWallA* PlaceHolder = GetWorld()->SpawnActor<AWallA>(
			WallPlaceholderActorClass,
			WallLocation,
			FRotator(0,FMath::RandRange(0,1)*90,0)
		);

		PlaceHolder->SetActorEnableCollision(false);
		PlaceHolder->SetActorScale3D(FVector(1.0f, 5.0f, 1.0f));
		StageWallLocations.RemoveAt(RandomIndex);
		PlaceHolder->SetLifeSpan(3.0f);
		PlaceHolder->OnDestroyed.AddDynamic(this, &ALevelMan::OnPlaceholderWallDestroyed);
	}
}

void ALevelMan::OnPlaceholderWallDestroyed(AActor* DestroyedActor)
{
	AWallA* NewWall = GetWorld()->SpawnActor<AWallA>(
		WallActorClass,
		DestroyedActor->GetActorLocation(),
		FRotator(DestroyedActor->GetActorRotation())
	);
	NewWall->SetActorScale3D(DestroyedActor->GetActorScale3D());
}