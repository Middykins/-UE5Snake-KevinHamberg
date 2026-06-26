// Fill out your copyright notice in the Description page of Project Settings.

#include "SnakeAIController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "WallA.h"
#include "SnakeGamemode.h"
#include "SnakeGameState.h"
#include "SnakeSegmentA.h"
#include "FoodA.h"
#include "SnakePawn.h"


// --- Helpers ---
static constexpr int32 CellSize = 100;

static FIntPoint WorldToCell(const FVector& W)
{
	return FIntPoint(
		FMath::RoundToInt(W.X / CellSize),
		FMath::RoundToInt(W.Y / CellSize)
	);
}

static int32 ManhattanCell(const FIntPoint& A, const FIntPoint& B)
{
	return FMath::Abs(A.X - B.X) + FMath::Abs(A.Y - B.Y);
}

static bool IsOpposite(EDirectionSnake A, EDirectionSnake B)
{
	// Enum order: Up=0, Left=1, Down=2, Right=3  -> opposite is +2 mod 4
	return ((((int32)A) + 2) % 4) == (int32)B;
}

static FIntPoint DirToStep(EDirectionSnake D)
{
	switch (D)
	{
	case EDirectionSnake::Up:    return FIntPoint(1, 0);
	case EDirectionSnake::Down:  return FIntPoint(-1, 0);
	case EDirectionSnake::Left:  return FIntPoint(0, -1);
	case EDirectionSnake::Right: return FIntPoint(0, 1);
	default: return FIntPoint(0, 0);
	}
}

EDirectionSnake ASnakeAIController::TurnLeft(EDirectionSnake Dir)
{
	switch (Dir)
	{
	case EDirectionSnake::Up:    return EDirectionSnake::Left;
	case EDirectionSnake::Left:  return EDirectionSnake::Down;
	case EDirectionSnake::Down:  return EDirectionSnake::Right;
	case EDirectionSnake::Right: return EDirectionSnake::Up;
	default: return Dir;
	}
}

EDirectionSnake ASnakeAIController::TurnRight(EDirectionSnake Dir)
{
	switch (Dir)
	{
	case EDirectionSnake::Up:    return EDirectionSnake::Right;
	case EDirectionSnake::Left:  return EDirectionSnake::Up;
	case EDirectionSnake::Down:  return EDirectionSnake::Left;
	case EDirectionSnake::Right: return EDirectionSnake::Down;
	default: return Dir;
	}
}

// --- Main functions ---
void ASnakeAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PrimaryActorTick.bCanEverTick = true;

	Snake = Cast<ASnakePawn>(InPawn);
	GameState = GetWorld() ? GetWorld()->GetGameState<ASnakeGameState>() : nullptr;
	GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;

	TArray<AActor*> FoundControllers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASnakePawn::StaticClass(), FoundControllers);
	for (AActor* Controller : FoundControllers) // Find the PlayerSnake among all SnakePawns in the world.
	{
		PlayerSnake = Cast<ASnakePawn>(Controller);
		if (PlayerSnake && PlayerSnake->IsPlayerControlled())
		{
			break;
		}
	}

	if(GameState)
	{
		GameState->OnDifficultyChanged.AddUObject(this, &ASnakeAIController::WallsToOccupiedCellsDelay);
	}

}

void ASnakeAIController::WallsToOccupiedCellsDelay() // Delay the wall query by a bit to ensure all walls are properly initialized 
{													 //in case of difficulty change during gameplay.
	FTimerHandle Timer;
	GetWorld()->GetTimerManager().SetTimer(Timer, this, &ASnakeAIController::WallsToOccupiedCells, 1.5f, false);
}

void ASnakeAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Snake) return;
	ElapsedTime += DeltaSeconds;

	if (ElapsedTime >= Snake->GetStepTime()) // Time to think about the next move!
	{
		ElapsedTime = 0.f;
		ThinkStep();
	}
}
void ASnakeAIController::ThinkStep()
{
	if (!Snake)
	{
		return;
	}
	UpdateOccupiedCells();
	Snake->NextDirection = ChooseSafeDirection();
}

void ASnakeAIController::WallsToOccupiedCells() // Query the world for wall locations and convert them to cell coordinates for easy blocking checks.
{
	Walls.Reset();

	TArray<AActor*> FoundWalls;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWallA::StaticClass(), FoundWalls);

	for (AActor* Wall : FoundWalls)
	{
		if (!Wall) continue;
		Walls.Add(WorldToCell(Wall->GetActorLocation()));
	}
}

void ASnakeAIController::UpdateOccupiedCells() // Update the list of occupied cells by the snake's body (and PlayerSnake's body in battle mode) 
{											   //to avoid collisions.
	BodyCells.Reset();

	auto AddSegments = [&](ASnakePawn* S) // Helper lambda to add all segments of a snake to the BodyCells list.
		{
			if (!S) return;
			for (ASnakeSegmentA* Seg : S->GetSegmentActors())
			{
				if (!Seg) continue;
				BodyCells.Add(WorldToCell(Seg->GetActorLocation()));
			}
		};

	
	AddSegments(Snake);
	if (GameMode && GameMode->versusModeCheck) // In battle mode, we also consider the PlayerSnake's body as blocked to avoid collisions.
	{ 
		AddSegments(PlayerSnake);
		BodyCells.Add(WorldToCell(PlayerSnake->GetActorLocation()));
	}

	// If head is part of segment list, remove it so we don't block ourselves
	BodyCells.Remove(WorldToCell(Snake->GetActorLocation()));
}

bool ASnakeAIController::IsCellBlocked(const FIntPoint& Cell) const
{
	return Walls.Contains(Cell) || BodyCells.Contains(Cell);
}

EDirectionSnake ASnakeAIController::ChooseSafeDirection()
{
	if (!Snake) return EDirectionSnake::Up; //if something goes wrong

	const FIntPoint Head = WorldToCell(Snake->GetActorLocation());
	const FIntPoint Food = GetFoodCell();

	//Greedy "eat now" rule: if any allowed safe move lands on food, take it.
	for (EDirectionSnake D : { Snake->CurrentDirection, TurnLeft(Snake->CurrentDirection), TurnRight(Snake->CurrentDirection) })
	{
		if (IsOpposite(D, Snake->CurrentDirection)) continue;
		const FIntPoint Next = Head + DirToStep(D);
		if (Next == Food && !IsCellBlocked(Next))
			return D;
	}

	struct FCand
	{
		EDirectionSnake Dir;
		bool bSafe;
		int32 DistToFood;
	};

	TArray<FCand> Cands;
	Cands.Reserve(3);

	auto Add = [&](EDirectionSnake D)
		{
			// no U-turn
			if (IsOpposite(D, Snake->CurrentDirection))
				return;

			const FIntPoint Next = Head + DirToStep(D);
			const bool bSafe = !IsCellBlocked(Next);
			const int32 Dist = ManhattanCell(Next, Food);

			Cands.Add({ D, bSafe, Dist });
		};

	Add(Snake->CurrentDirection);
	Add(TurnLeft(Snake->CurrentDirection));
	Add(TurnRight(Snake->CurrentDirection));

	if (Cands.Num() == 0) // No valid moves? This shouldn't happen, but if it does, just keep going forward and hope for the best.
		return Snake->CurrentDirection;

	// Prefer safe moves. If none are safe, we must pick from all candidates.
	TArray<const FCand*> Pool;
	Pool.Reserve(Cands.Num());

	for (const FCand& C : Cands)
	{
		if (C.bSafe)
			Pool.Add(&C);
	}

	if (Pool.Num() == 0)
	{
		for (const FCand& C : Cands)
			Pool.Add(&C);
	}

	// Find the minimum distance-to-food among the pool.
	int32 BestDist = TNumericLimits<int32>::Max();
	for (const FCand* C : Pool)
	{
		BestDist = FMath::Min(BestDist, C->DistToFood);
	}

	// Tie breaker to avoid oscillations around the food
	// If multiple moves have the same best distance, prefer:
	// Forward > Left > Right (stable and reduces "orbiting").
	auto Priority = [&](EDirectionSnake D) -> int32
		{
			if(GameMode && !GameMode->versusModeCheck && BestDist < 3)
			{
				// In cooperative mode, when close to food, prefer orbiting, to allow PlayerSnake to get it.
				// Only orbit when close to food to avoid unnecessary circling.
				if (D == TurnRight(Snake->CurrentDirection)) return 0;         // right
				if (D == TurnLeft(Snake->CurrentDirection)) return 1;          // left
				return 2;                                                      // forward
			}
			if (D == Snake->CurrentDirection) return 0;                    // forward
			if (D == TurnLeft(Snake->CurrentDirection)) return 1;          // left
			return 2;                                                      // right
		};

	const FCand* Best = nullptr;
	for (const FCand* C : Pool)
	{
		if (C->DistToFood != BestDist)
			continue;

		if (!Best || Priority(C->Dir) < Priority(Best->Dir))
			Best = C;
	}

	return Best ? Best->Dir : Snake->CurrentDirection;
}

FIntPoint ASnakeAIController::GetFoodCell() const
{
	if (!Snake) return FIntPoint::ZeroValue;

	TArray<AActor*> FoundFood;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AFoodA::StaticClass(), FoundFood);

	const FIntPoint Head = WorldToCell(Snake->GetActorLocation());

	// fallback: no food found
	if (FoundFood.Num() == 0) return Head;

	// pick nearest food by manhattan
	int32 BestDist = TNumericLimits<int32>::Max();
	FIntPoint BestCell = Head;

	for (AActor* Food : FoundFood)
	{
		if (!Food) continue;
		const FIntPoint C = WorldToCell(Food->GetActorLocation());
		const int32 D = ManhattanCell(Head, C);
		if (D < BestDist)
		{
			BestDist = D;
			BestCell = C;
		}
	}
	return BestCell;
}
