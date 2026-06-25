// Fill out your copyright notice in the Description page of Project Settings.

#include "SnakePawn.h"
#include "WallA.h"
#include "FoodA.h"
#include "SnakeSegmentA.h"
#include "SnakeGameState.h"
#include "SnakeGameMode.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"

// ========== CONSTRUCTOR ==========

ASnakePawn::ASnakePawn()
{

	PrimaryActorTick.bCanEverTick = true;
	
	// Setup components
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	

	//Attach hierarchy
	RootComponent = CollisionComponent;
	MeshComponent->SetupAttachment(RootComponent);
	SpringArmComponent->SetupAttachment(MeshComponent);
	CameraComponent->SetupAttachment(SpringArmComponent);


}

// ========== INITIALIZATION ==========

void ASnakePawn::BeginPlay()
{

	Super::BeginPlay();

	GameState = GetWorld() ? GetWorld()->GetGameState<ASnakeGameState>() : nullptr;

	GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASnakeGameMode>() : nullptr;

	// Determine player index based on controller ID
	if (Cast<APlayerController>(GetController()) != nullptr && Cast<APlayerController>(GetController())->GetLocalPlayer()->GetControllerId() == 0)
	{ //Single player or Player 1 in multiplayer
		PlayerIndex = 1;
		SetupInput();
	}
	else // Player 2 in multiplayer (or AI snake in singleplayer)
	{
		PlayerIndex = 2;
		GameMode->OnGameStateChanged.AddUObject(this, &ASnakePawn::CheckMultiplayer); // Only listen on P2, since P1 will always be present
		MeshComponent->SetMaterial(0, P2Mat);
	}

	if (CollisionComponent)
	{
		CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &ASnakePawn::OnOverlapBegin);
	}

	InitializeSegments();
	InitializeMovement();

	GameState->OnDifficultyChanged.AddUObject(this, &ASnakePawn::UpdateDifficultyOptions);
}

void ASnakePawn::SetupInput()
{
	// Setup Enhanced Input System
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	ULocalPlayer* LP = PC->GetLocalPlayer();
	if (!LP)
	{
		return;
	}
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (Subsystem)
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}

void ASnakePawn::InitializeSegments()
{
	// Clear existing data
	SnakeSegments.Empty();
	SnakeSegmentActors.Empty();
	SegmentTargetPositions.Empty();

	// Spawn initial segments
	for (int32 i = 0; i < SegmentLength; i++)
	{
		// Create segment data
		FSnakeSegment Segment;
		Segment.Position = GetActorLocation() - (i * GetDirectionVector(CurrentDirection)) * GridCellSize;
		Segment.Rotation = GetActorRotation();
		SnakeSegments.Add(Segment);

		// Spawn segment actor if class is valid
		if (!SegmentActorClass)
		{
			return;
		}
		
		ASnakeSegmentA* SegmentActor = GetWorld()->SpawnActor<ASnakeSegmentA>(SegmentActorClass);
		if (SegmentActor)
		{
			if (PlayerIndex == 1)
			{ // P1 segments use same material as head
				SegmentActor->MeshComponent->SetMaterial(0, MeshComponent->GetMaterial(0));
			}
			else if (PlayerIndex == 2)
			{ // P2 segments use P2Mat
				SegmentActor->MeshComponent->SetMaterial(0, P2Mat);
			}
			SegmentActor->SetActorLocation(Segment.Position);
			SegmentActor->SetActorRotation(Segment.Rotation);
			SnakeSegmentActors.Add(SegmentActor);
			SegmentTargetPositions.Add(Segment.Position);
		}
	}
}

void ASnakePawn::InitializeMovement() // Sets initial target position and rotation to current location and rotation
{
	TargetPosition = GetActorLocation();
	TargetRotation = GetActorRotation();
	NextDirection = CurrentDirection;
	ElapsedTime = 0.0f;
}

// ========== TICK ==========

void ASnakePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;

	// Handle step-based movement
	if (ElapsedTime >= StepTime)
	{
		HandleStepTick();
		ElapsedTime = 0.0f;
	}

	// Update smooth movement and rotation
	UpdateHeadMovement(DeltaTime);
	UpdateSegmentPositions(DeltaTime);
	UpdateSegmentRotations(DeltaTime);
}

void ASnakePawn::HandleStepTick()
{
	// Update direction from input
	CurrentDirection = NextDirection;
	// Calculate new target position for head
	FVector CurrentPosition = GetActorLocation();

	// Snap target position to grid to prevent floating point drift
	FVector SnappedPosition = FVector(
		FMath::RoundToFloat(CurrentPosition.X / GridCellSize) * GridCellSize,
		FMath::RoundToFloat(CurrentPosition.Y / GridCellSize) * GridCellSize,
		FMath::RoundToFloat(CurrentPosition.Z / GridCellSize) * GridCellSize
	);

	// Move target position one cell in the current direction
	TargetPosition = SnappedPosition + GetDirectionVector(CurrentDirection) * GridCellSize;
	TargetRotation = GetDirectionRotation(CurrentDirection);
	
	// Shift segment target positions (each segment follows the one ahead)
	for (int32 i = SegmentTargetPositions.Num() - 1; i > 0; i--)
	{
		SegmentTargetPositions[i] = SegmentTargetPositions[i - 1];
	}
	// First segment target = head's current position
	SegmentTargetPositions[0] = SnappedPosition;
}

void ASnakePawn::UpdateHeadMovement(float DeltaTime)
{
	if (JumpTick > 0) // If in jump state (after colliding with other snake in multiplayer), 
	{				  //move upwards for a short time to visually jump over the other snake.
		TargetPosition.Z += 10000; //Absurdly high value for a quick jump, will be clamped to max jump height below
		TargetPosition.Z = FMath::RoundToFloat(TargetPosition.Z / GridCellSize) * GridCellSize; // Snap to grid to prevent floating point issues
		TargetPosition.Z = FMath::Clamp(TargetPosition.Z, GridCellSize, GridCellSize * 2);
		JumpTick--; // Decrease jump tick, will return to normal movement after it reaches 0
	}
	if (TargetPosition.Z > GridCellSize && JumpTick <= 0) // If not in jump state and somehow above normal height, snap back down to normal height
	{
		TargetPosition.Z = GridCellSize;
	}
	// Interpolate position
	FVector NewLocation = FMath::VInterpConstantTo(
		GetActorLocation(),
		TargetPosition,
		DeltaTime,
		GridCellSize / StepTime
	);
	SetActorLocation(NewLocation);

	// Interpolate rotation
	FRotator NewRotation = FMath::RInterpTo(
		GetActorRotation(),
		TargetRotation,
		DeltaTime,
		RotationSpeed
	);
	SetActorRotation(NewRotation);
}

void ASnakePawn::UpdateSegmentPositions(float DeltaTime)
{
	const float InterpSpeed = GridCellSize / StepTime; // Speed to reach target in one step

	for (int32 i = 0; i < SnakeSegmentActors.Num(); i++)
	{
		if (!SnakeSegmentActors[i])
		{
			continue;
		}

		FVector NewLocation = FMath::VInterpConstantTo(
			SnakeSegmentActors[i]->GetActorLocation(),
			SegmentTargetPositions[i],
			DeltaTime,
			InterpSpeed
		);
		SnakeSegmentActors[i]->SetActorLocation(NewLocation);
	}
}

void ASnakePawn::UpdateSegmentRotations(float DeltaTime)
{
	for (int32 i = 0; i < SnakeSegmentActors.Num(); i++)
	{
		if (!SnakeSegmentActors[i])
		{
			continue;
		}

		FRotator SegmentRotation;

		if (i == 0)
		{
			// First segment follows head rotation
			SegmentRotation = GetActorRotation();
		}
		else
		{
			// Other segments look towards previous segment
			FVector Direction = SnakeSegmentActors[i - 1]->GetActorLocation() -
				SnakeSegmentActors[i]->GetActorLocation();
			SegmentRotation = Direction.Rotation();
		}

		FRotator NewRotation = FMath::RInterpTo(
			SnakeSegmentActors[i]->GetActorRotation(),
			SegmentRotation,
			DeltaTime,
			RotationSpeed
		);
		SnakeSegmentActors[i]->SetActorRotation(NewRotation);
	}
}

// ========== COLLISION ==========

void ASnakePawn::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}
	// Check if collided with food
	if (AFoodA* Food = Cast<AFoodA>(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("Food eaten!"));
		if (GameState)
		{
			FSnakeDataTable Config;
			if(GameState->GetStageConfig(GameState->CurrentStage, Config))
			{
				for(int i = 0; i < Config.SizeUp; i++)
				{
					Grow();
					if (GameMode && !GameMode->versusModeCheck) // In cooperative mode, all snakes grow when one eats food.
					{										  // In battle mode, only the snake that eats the food grows.
						TArray<AActor*> FoundSnakes;
						UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASnakePawn::StaticClass(), FoundSnakes);
						for (AActor* Actor : FoundSnakes)
						{
							ASnakePawn* Snake = Cast<ASnakePawn>(Actor);
							if (Snake && Snake != this)
							{
								Snake->Grow();
							}
						}
					}
				}
			}
			GameState->OnFoodEaten.Broadcast(OtherActor, PlayerIndex);
		}
	}
	else if (ASnakeSegmentA* Segment = Cast<ASnakeSegmentA>(OtherActor)) // Collided with a snake segment (own or other snake's)
	{
		if(Segment == SnakeSegmentActors[0] ||(SnakeSegmentActors.Num() > 1 && Segment == SnakeSegmentActors[1]))
		{
			// Collided with first segment - ignore (head can overlap first segment)
			return;
		}
		if (!SnakeSegmentActors.Contains(Segment) && GameMode && !GameMode->versusModeCheck) // Collided with other snake's segment in cooperative mode
		{																				   // Jump over it instead of dying
			JumpTick = 1 / StepTime * 1.5f;
			return;
		}
		else if(!SnakeSegmentActors.Contains(Segment) && GameMode && GameMode->versusModeCheck)
		{
			// Collided with other snake's segment in battle mode - die
			GameMode->Winner = 3 - PlayerIndex;
			Die();
			return;
		}
		// Collided with own segment - die
		// AI snake can collide with itself without dying in cooperative mode
		// Design choice to make AI more forgiving and prevent it from getting stuck by its own body, 
		// since it doesn't have player skill to rely on to get out of those situations like a human player would.
		if (!GameMode->versusModeCheck && GameMode->AIActiveCheck && PlayerIndex == 2)
		{
			return;
		}
		GameMode->Winner = 3 - PlayerIndex; // Set winner to the other player
		Die();
	}
	else if(AWallA* Wall = Cast<AWallA>(OtherActor))
	{
		// Collided with wall - die
		GameMode->Winner = 3 - PlayerIndex;
		Die();
	}
}
// ========== SEGMENTS ==========

void ASnakePawn::Grow()
{
	FSnakeSegment Segment;
	Segment.Position = SnakeSegmentActors.Last()->GetTargetLocation();
	Segment.Rotation = SnakeSegmentActors.Last()->GetActorRotation();
	SnakeSegments.Add(Segment);


	// Spawn segment actor if class is valid
	if (!SegmentActorClass)
	{
		return;
	}

	ASnakeSegmentA* SegmentActor = GetWorld()->SpawnActor<ASnakeSegmentA>(SegmentActorClass);
	if (SegmentActor) 
	{
		if (PlayerIndex == 1) // P1 segments use same material as head
		{
			SegmentActor->MeshComponent->SetMaterial(0, MeshComponent->GetMaterial(0));
		}
		else if (PlayerIndex == 2) // P2 segments use P2Mat
		{
			SegmentActor->MeshComponent->SetMaterial(0, P2Mat);
		}
		SegmentActor->SetActorLocation(Segment.Position);
		SegmentActor->SetActorRotation(Segment.Rotation);
		SnakeSegmentActors.Add(SegmentActor);
		SegmentTargetPositions.Add(Segment.Position);
	}
}

// ========== INPUT ==========

void ASnakePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	APlayerController* PC = Cast<APlayerController>(GetController());
	if(!PC)
	{
		return;
	}
	ULocalPlayer* LP = PC->GetLocalPlayer();

	if (!LP)
	{
		return;
	}
	if (LP->GetControllerId() == 1) // Only bind inputs for Player 1
	{
		return;
	}

	UEnhancedInputComponent* EnhancedInputComponent =
		Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent)
	{
		return;
	}
	
	// Bind turn action
	EnhancedInputComponent->BindAction(
		TurnActionP1,
		ETriggerEvent::Started,
		this,
		&ASnakePawn::TurnP1
	);

		EnhancedInputComponent->BindAction(
			TurnActionP2,
			ETriggerEvent::Started,
			this,
			&ASnakePawn::TurnP2
		);
	
}

void ASnakePawn::TurnP1(const FInputActionValue& Value)
{
	float Input = Value.Get<float>();

	// Calculate next direction
	// Input > 0 = right turn (+1 direction)
	// Input <= 0 = left turn (-1 direction, which is +3 mod 4)
	int32 Offset = (Input > 0.0f) ? 1 : 3;
	int32 DirectionIndex = (static_cast<int32>(CurrentDirection) + Offset) % 4;

	NextDirection = static_cast<EDirectionSnake>(DirectionIndex);
}

void ASnakePawn::TurnP2(const FInputActionValue& Value)
{
	if (GameMode && !GameMode->multiplayerCheck) // If not in multiplayer mode.
	{
		return;
	}
	if (GameMode && GameMode->AIActiveCheck) // If in AI mode, Player 2 input is disabled.
	{
		return;
	}
	float Input = Value.Get<float>();
	APlayerController* OtherSnake = UGameplayStatics::GetPlayerController(GetWorld(), 1);
	// Calculate next direction
	// Input > 0 = right turn (+1 direction)
	// Input <= 0 = left turn (-1 direction, which is +3 mod 4)
	int32 Offset = (Input > 0.0f) ? 1 : 3;
	int32 DirectionIndex = (static_cast<int32>(OtherSnake->GetPawn<ASnakePawn>()->CurrentDirection) + Offset) % 4;
	OtherSnake->GetPawn<ASnakePawn>()->NextDirection = static_cast<EDirectionSnake>(DirectionIndex);

}

// ========== UTILITIES ==========

FVector ASnakePawn::GetDirectionVector(EDirectionSnake Direction) const
{
	switch (Direction)
	{
	case EDirectionSnake::Up:
		return FVector(1.0f, 0.0f, 0.0f);

	case EDirectionSnake::Left:
		return FVector(0.0f, -1.0f, 0.0f);

	case EDirectionSnake::Down:
		return FVector(-1.0f, 0.0f, 0.0f);

	case EDirectionSnake::Right:
		return FVector(0.0f, 1.0f, 0.0f);

	default:
		return FVector::ZeroVector;
	}
}

FRotator ASnakePawn::GetDirectionRotation(EDirectionSnake Direction) const
{
	return GetDirectionVector(Direction).Rotation();
}

TArray<ASnakeSegmentA*> ASnakePawn::GetSegmentActors() const
{
	return SnakeSegmentActors;
}

float ASnakePawn::GetStepTime() const
{
	return StepTime;
}

// ========== EVENTS ==========

void ASnakePawn::Die()
{
	UE_LOG(LogTemp, Warning, TEXT("Snake died!"));

	if (GameMode)
	{
		GameMode->GameEnd();
	}
}

void ASnakePawn::UpdateDifficultyOptions()
{
	FSnakeDataTable Config;
	if(GameState && GameState->GetStageConfig(GameState->CurrentStage, Config))
	{
		StepTime = Config.StepTime;
	}
}

void ASnakePawn::CheckMultiplayer() // If in singleplayer mode and Player 2 snake is present, 
{									//destroy Player 2 snake since it shouldn't exist in singleplayer.

	if (GameMode && !GameMode->multiplayerCheck && GameMode->CurrentGameState == EGameState::Game)
	{
		for (ASnakeSegmentA* SegmentActor : SnakeSegmentActors)
		{
			if (SegmentActor) // Destroy all segment actors of Player 2 snake
			{
				SegmentActor->Destroy();
			}
		}
		Destroy(); // Destroy Player 2 snake pawn
	}
}