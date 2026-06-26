// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuW.h"
#include "SnakeGameMode.h"

void UMainMenuW::NativeConstruct()
{
	Super::NativeConstruct();

	GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;
	
	if (GameMode)
	{
		GameMode->OnGameStateChanged.AddUObject(this, &UMainMenuW::OnGameStateChanged);
	}

	if (PlayButton)
	{
		PlayButton->OnClicked.AddDynamic(this, &UMainMenuW::OnPlayButtonClicked);
	}

	if(BattleCheckBox)
	{
		BattleCheckBox->OnCheckStateChanged.AddDynamic(this, &UMainMenuW::OnBattleCheckBoxChanged);
	}

	if(AICheckBox)
	{
		AICheckBox->OnCheckStateChanged.AddDynamic(this, &UMainMenuW::OnAICheckBoxChanged);
		AICheckBox->SetVisibility(ESlateVisibility::Hidden);
	}

	PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
}


void UMainMenuW::OnGameStateChanged() //Visibility and input handling based on the current game state
{
	if (GameMode && GameMode->GetCurrentGameState() == EGameState::MainMenu)
	{
		SetVisibility(ESlateVisibility::Visible);
		
		if (PC)
		{
			PC->SetShowMouseCursor(true);
			PC->SetInputMode(FInputModeUIOnly());
			PC->SetPause(true);
		}
	}
	else if (GameMode && GameMode->GetCurrentGameState() == EGameState::Game)
	{
		SetVisibility(ESlateVisibility::Hidden);

		if (PC)
		{
			PC->SetShowMouseCursor(false);
			PC->SetInputMode(FInputModeGameOnly());
			PC->SetPause(false);
		}
	}
}

void UMainMenuW::OnPlayButtonClicked() //Starts the game
{
	if (GameMode)
	{
		GameMode->GameStart();
	}
}

void UMainMenuW::OnBattleCheckBoxChanged(bool bIsChecked) //Sets battle mode and updates the visibility of the AI checkbox accordingly
{
	if (GameMode)
	{
		GameMode->multiplayerCheck = bIsChecked;
		GameMode->versusModeCheck = bIsChecked;
		if (AICheckBox)
		{
			AICheckBox->SetVisibility(bIsChecked ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
			AICheckBox->SetIsChecked(false);
			GameMode->AIActiveCheck = false;
		}
	}
}


void UMainMenuW::OnAICheckBoxChanged(bool bIsChecked) //Sets AI mode
{
	if (GameMode)
	{
		GameMode->AIActiveCheck = bIsChecked;
	}
}