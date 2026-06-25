#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "OutroW.generated.h"

class ASnakeGameMode;

UCLASS()
class SNAKEGAME_API UOutroW : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI/Text")
	UTextBlock* FinalScoreText;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI/Text")
	UTextBlock* WinnerPlayer;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI/Text")
	UTextBlock* FinalScoreTextP1;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI/Text")
	UTextBlock* FinalScoreTextP2;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI/Button")
	UButton* RestartButton;
	
	UFUNCTION()
	void OnRestartButtonClicked();

	void OnGameStateChanged();

private:
	ASnakeGameMode* GameMode;

	APlayerController* PC;
};