// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "FoodA.generated.h"

class ASnakeGameState;
class ASnakeGamemode;
UCLASS()
class SNAKEGAME_API AFoodA : public AActor
{
	GENERATED_BODY()

public:	
	AFoodA();
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere ,BlueprintReadOnly, Category = "Snake|Food")
	int Height = 1;

protected:
	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComponent;
	

	UFUNCTION(BlueprintCallable, Category = "Snake|Food")
	void Respawn(AActor* Food, int32 Player);

	UFUNCTION(BlueprintCallable, Category = "Snake|Food")
	void DifficultyChanged();

	UFUNCTION(BlueprintCallable, Category = "Snake|Food")
	bool SpawnAgain(FVector Location);
};
