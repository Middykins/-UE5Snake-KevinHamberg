// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "SnakeSegmentA.generated.h"


UCLASS()
class SNAKEGAME_API ASnakeSegmentA : public AActor
{
	GENERATED_BODY()

public:
	ASnakeSegmentA();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComponent;

};