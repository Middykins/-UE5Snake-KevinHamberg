// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/CheckBox.h"
#include "MainMenuW.generated.h"

class ASnakeGameMode;

UCLASS()
class SNAKEGAME_API UMainMenuW : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* PlayButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TitleText;

	UPROPERTY(meta = (BindWidget))
	UCheckBox* BattleCheckBox;

	UPROPERTY(meta = (BindWidget))
	UCheckBox* AICheckBox;
	
	UFUNCTION()
	void OnPlayButtonClicked();

	UFUNCTION()
	void OnGameStateChanged();

	UFUNCTION()
	void OnBattleCheckBoxChanged(bool bIsChecked);

	UFUNCTION()
	void OnAICheckBoxChanged(bool bIsChecked);

private:
	ASnakeGameMode* GameMode;

	APlayerController* PC;
};