// Fill out your copyright notice in the Description page of Project Settings.


#include "SnakeGameMode.h"
#include "MainMenuW.h"
#include "LevelMan.h"
#include "FoodA.h"
#include "SnakePawn.h"
#include "SnakeAIController.h"
#include "OutroW.h"

ASnakeGameMode::ASnakeGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
	GameStateClass = ASnakeGameState::StaticClass();
	
}

void ASnakeGameMode::BeginPlay()
{
	Super::BeginPlay();
	SetGameState(EGameState::MainMenu);
	Setup();
	if (SoundTrackSFX)
	{
		UGameplayStatics::PlaySound2D(this, SoundTrackSFX);
	}
	OnGameStateChanged.Broadcast();

	ASnakeGameState* SnakeGameState = GetGameState<ASnakeGameState>();
	if(SnakeGameState)
	{
		SnakeGameState->OnDifficultyChanged.AddUObject(this, &ASnakeGameMode::SoundtrackSpeed);
		SnakeGameState->OnFoodEaten.AddUObject(this, &ASnakeGameMode::PlayFoodEatSound);
	}
}

void ASnakeGameMode::Setup()
{

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC)
	{
		return;
	}

	if (MainMenuWidgetClass)
	{
		MainMenuWidget = CreateWidget<UMainMenuW>(PC, MainMenuWidgetClass);
		if (MainMenuWidget)
		{
			MainMenuWidget->AddToViewport(0); // 0 = z-order
		}
	}

	if (OutroWidgetClass)
	{
		OutroWidget = CreateWidget<UOutroW>(PC, OutroWidgetClass);
		if (OutroWidget)
		{
			OutroWidget->AddToViewport(0); // 0 = z-order (same as main menu)
			OutroWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (LevelManagerClass)
	{
		LevelManager = GetWorld()->SpawnActor<ALevelMan>(LevelManagerClass);
	}
}

void ASnakeGameMode::GameStart()
{
	SetGameState(EGameState::Game);

	if (multiplayerCheck)
	{
		if (AIActiveCheck) // If AI mode, spawn an AI controller and possess the second snake pawn with it
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			ASnakeAIController* AIController = GetWorld()->SpawnActor<ASnakeAIController>(ASnakeAIController::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
			TArray<AActor*> FoundControllers;
			UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASnakePawn::StaticClass(), FoundControllers);
			for (AActor* Controller : FoundControllers) // Find the second snake pawn that is not player-controlled 
			{											//and possess it with the AI controller
				ASnakePawn* SnakePawn = Cast<ASnakePawn>(Controller);
				if (SnakePawn && !SnakePawn->IsPlayerControlled())
				{
					AIController->Possess(SnakePawn);
					break; //found it
				}
			}
		}
		else // If not AI mode, create a second player controller for the second snake pawn
		{
			P2 = UGameplayStatics::CreatePlayer(GetWorld(), 1, true);
		}

		if (versusModeCheck) // If battle mode, spawn a second food actor for the second player
		{
			GetWorld()->SpawnActor<AFoodA>(FoodActorClass, FVector(999.f, 999.f, 999.f), FRotator::ZeroRotator);
		}
		else // If not battle mode, set the food height to 2 for cooperative mode 
			 //(so they have to work together)
		{
			AFoodA* FoodActor = Cast<AFoodA>(UGameplayStatics::GetActorOfClass(GetWorld(), AFoodA::StaticClass()));
			if (FoodActor)
			{
				FoodActor->Height = 2;
			}
		}
	}
	if (LevelManager)
	{
		LevelManager->GenerateLevel();
	}
	
}

void ASnakeGameMode::GameEnd()
{
	SetGameState(EGameState::Outro);

	for (int i = 1; i < UGameplayStatics::GetNumPlayerControllers(GetWorld()); i++) // Remove all player controllers except the first one 
	{															//(main menu controller) to prevent issues when returning to main menu
		UGameplayStatics::RemovePlayer(UGameplayStatics::GetPlayerController(GetWorld(), i), false);
	}
	if (SoundTrackSFX)
	{
		SoundTrackSFX->PitchMultiplier = 1.0f;
	}
}

void ASnakeGameMode::SetGameState(EGameState NewState)
{
	if(CurrentGameState == NewState)
	{
		return; // No state change, do nothing
	}

	CurrentGameState = NewState;

	OnGameStateChanged.Broadcast();

	UE_LOG(LogTemp, Warning, TEXT("GameState changed to: %d"), (int32)CurrentGameState);
}

int ASnakeGameMode::GetFinalScore(int32 Player) const
{
	ASnakeGameState* SnakeGameState = GetGameState<ASnakeGameState>();
	if (SnakeGameState)
	{
		return SnakeGameState->GetScore(Player);
	}
	return 0;
}

void ASnakeGameMode::SoundtrackSpeed()
{
	ASnakeGameState* SnakeGameState = GetGameState<ASnakeGameState>();
	if (SnakeGameState && SoundTrackSFX)
	{
		float NewPitch = SoundTrackSFX->GetPitchMultiplier() + 0.1f;
		SoundTrackSFX->PitchMultiplier = NewPitch;
	}
}

void ASnakeGameMode::PlayFoodEatSound(AActor* Actor, int32 Player)
{
	if (FoodEatenSFX)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FoodEatenSFX, Actor->GetActorLocation());
	}
}