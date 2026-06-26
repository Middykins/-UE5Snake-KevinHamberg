// Fill out your copyright notice in the Description page of Project Settings.


#include "FoodA.h"
#include "SnakeGameState.h"
#include "WallA.h"
#include "SnakePawn.h"
#include "SnakeGameMode.h"
#include "SnakeSegmentA.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

AFoodA::AFoodA()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	
	RootComponent = MeshComponent;
}

void AFoodA::BeginPlay()
{
	Super::BeginPlay();

	ASnakeGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ASnakeGameState>() : nullptr;
	ASnakeGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;
	if (GameState)
	{
		GameState->OnFoodEaten.AddUObject(this, &AFoodA::Respawn);
		GameState->OnDifficultyChanged.AddUObject(this, &AFoodA::DifficultyChanged);
	}
	if(GameMode)
	{
		GameMode->OnGameStateChanged.AddUObject(this, &AFoodA::DifficultyChanged);
	}
	Respawn(this, 0);
}

void AFoodA::DifficultyChanged()
{
	FTimerHandle Timer;
	FTimerDelegate Delegate;
	Delegate.BindUObject(this, &AFoodA::Respawn, (AActor*)this, 0);
	GetWorld()->GetTimerManager().SetTimer(Timer, Delegate, 0.2f, false);
}

void AFoodA::Respawn(AActor* Food, int32 Player)
{	
	if (Food != nullptr && Food != this)
	{
		return;
	}

	TArray<AActor*> OverlappingActors;
	FVector NewLocation = FVector(FMath::RandRange(-19, 19), FMath::RandRange(-19, 19), Height);
	NewLocation *= 100.0f; // Convert to world units (assuming 1 unit = 1 cm)
	SetActorLocation(NewLocation);

	if (SpawnAgain(NewLocation))
	{
		Respawn(Food, Player);
	}
}

bool AFoodA::SpawnAgain(FVector Location)
{
	TArray<AActor*> OverlappingActors;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	return (UKismetSystemLibrary::BoxOverlapActors(GetWorld(), Location, FVector(50.0f, 50.0f, 50.0f), TArray<TEnumAsByte<EObjectTypeQuery>>(), AWallA::StaticClass(), ActorsToIgnore, OverlappingActors)) ||
		(UKismetSystemLibrary::BoxOverlapActors(GetWorld(), Location, FVector(50.0f, 50.0f, 50.0f), TArray<TEnumAsByte<EObjectTypeQuery>>(), ASnakePawn::StaticClass(), ActorsToIgnore, OverlappingActors)) ||
		(UKismetSystemLibrary::BoxOverlapActors(GetWorld(), Location, FVector(50.0f, 50.0f, 50.0f), TArray<TEnumAsByte<EObjectTypeQuery>>(), ASnakeSegmentA::StaticClass(), ActorsToIgnore, OverlappingActors)) ||
		(UKismetSystemLibrary::BoxOverlapActors(GetWorld(), Location, FVector(50.0f, 50.0f, 50.0f), TArray<TEnumAsByte<EObjectTypeQuery>>(), AFoodA::StaticClass(), ActorsToIgnore, OverlappingActors));
}

