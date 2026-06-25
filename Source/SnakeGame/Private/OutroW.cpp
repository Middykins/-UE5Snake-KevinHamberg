#include "OutroW.h"
#include "SnakeGameMode.h"


void UOutroW::NativeConstruct()
{
	Super::NativeConstruct();

	GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;
	if (RestartButton)
	{
		RestartButton->OnClicked.AddDynamic(this, &UOutroW::OnRestartButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("RestartButton not found on OutroWidget!"));
	}
	if (GameMode)
	{
		GameMode->OnGameStateChanged.AddUObject(this, &UOutroW::OnGameStateChanged);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GameMode not found in OutroWidget!"));
	}

	PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
}

void UOutroW::OnGameStateChanged()
{
	if (GameMode && GameMode->GetCurrentGameState() == EGameState::Outro)
	{
		SetVisibility(ESlateVisibility::Visible);
		if (FinalScoreText)
		{
			FinalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Final Score: %d"), GameMode->GetFinalScore(0))));
		}
		if(FinalScoreTextP1)
		{
			FinalScoreTextP1->SetText(FText::FromString(FString::Printf(TEXT("Player 1 Score: %d"), GameMode->GetFinalScore(1))));
		}
		if(FinalScoreTextP2)
		{
			FinalScoreTextP2->SetText(FText::FromString(FString::Printf(TEXT("Player 2 Score: %d"), GameMode->GetFinalScore(2))));
		}
		if(GameMode->versusModeCheck && WinnerPlayer)
		{
			FinalScoreText->SetVisibility(ESlateVisibility::Hidden);
			FString WinnerText = GameMode->Winner == 1 ? "Player 1 Wins!" : (GameMode->Winner == 2 ? "Player 2 Wins!" : "It's a Tie!");
			WinnerPlayer->SetText(FText::FromString(WinnerText));
		}
		else
		{
		if (WinnerPlayer)
		{
				WinnerPlayer->SetText(FText::FromString("Game Over!"));
		}
		}
		if(!GameMode->multiplayerCheck)
		{
			FinalScoreTextP1->SetVisibility(ESlateVisibility::Hidden);
			FinalScoreTextP2->SetVisibility(ESlateVisibility::Hidden);
		}

		if (PC)
		{
			PC->SetShowMouseCursor(true);
			PC->SetInputMode(FInputModeUIOnly());
			PC->SetPause(true);
		}
	}
	else if (GameMode && GameMode->GetCurrentGameState() == EGameState::MainMenu)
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

void UOutroW::OnRestartButtonClicked()
{
	if (GameMode)
	{
		UGameplayStatics::OpenLevel(GetWorld(), FName(*UGameplayStatics::GetCurrentLevelName(GetWorld())));
	}
}