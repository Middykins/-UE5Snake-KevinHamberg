// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "SnakeGameState.h"
#include "Sound/SoundCue.h"
#include "SnakeGameMode.generated.h"

class UMainMenuW;

class UOutroW;

class ALevelMan;

class AFoodA;

DECLARE_MULTICAST_DELEGATE(FOnGameStateChanged);

UENUM(BlueprintType)
enum class EGameState : uint8
{
	MainMenu = 0,
	Game = 1,
	Outro = 2
};

UCLASS()
class SNAKEGAME_API ASnakeGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:
	ASnakeGameMode();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Game")
	void GameStart();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void GameEnd();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void SetGameState(EGameState NewState);

	UFUNCTION(BlueprintCallable, Category = "Game")
	int GetFinalScore(int32 Player) const;
	
	UFUNCTION(BlueprintCallable, Category = "Game/Sound")
	void SoundtrackSpeed();

	UFUNCTION(BlueprintCallable, Category = "Game/Sound")
	void PlayFoodEatSound(AActor* actor,int32 Player);

	void Setup();

	FOnGameStateChanged OnGameStateChanged;

	EGameState GetCurrentGameState() const { return CurrentGameState; }

	EGameState CurrentGameState;

	APlayerController* P2;

	UPROPERTY(BlueprintReadOnly, Category = "Game/Mode")
	bool multiplayerCheck = false;

	UPROPERTY(BlueprintReadOnly, Category = "Game/Mode")
	bool versusModeCheck = false;

	UPROPERTY(BlueprintReadOnly, Category = "Game/Mode")
	bool AIActiveCheck = false;

	int32 Winner = 0;

private:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UMainMenuW> MainMenuWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UOutroW> OutroWidgetClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ALevelMan> LevelManagerClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Food", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AFoodA> FoodActorClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	USoundCue* SoundTrackSFX = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	USoundCue* FoodEatenSFX = nullptr;

	UMainMenuW* MainMenuWidget;

	UOutroW* OutroWidget;

	ALevelMan* LevelManager;
};
