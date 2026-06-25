#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "SnakeAIController.generated.h"

class ASnakePawn;
class ASnakeGameState;
class ASnakeGameMode;
class AFoodA;
class ASnakeSegmentA;

enum class EDirectionSnake : uint8;
UCLASS()
class SNAKEGAME_API ASnakeAIController : public AAIController
{
	GENERATED_BODY()

public:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;
	void WallsToOccupiedCells();
protected:
	ASnakePawn* Snake;
	ASnakePawn* PlayerSnake;
	TArray<FIntPoint> Walls;
	TArray<FIntPoint> PlayerCells;
	TArray<FIntPoint> BodyCells;
	EDirectionSnake ChooseSafeDirection();

	static EDirectionSnake TurnLeft(EDirectionSnake Dir);

	static EDirectionSnake TurnRight(EDirectionSnake Dir);

	ASnakeGameState* GameState;
	ASnakeGameMode* GameMode;

	float ElapsedTime = 0.f;
private:
	void ThinkStep();
	void UpdateOccupiedCells();
	void WallsToOccupiedCellsDelay();
	bool IsCellBlocked(const FIntPoint& Cell) const;
	FIntPoint GetFoodCell() const;
};