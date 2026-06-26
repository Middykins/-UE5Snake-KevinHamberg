// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "FloorA.generated.h"

class ALevelMan;

UCLASS()
class SNAKEGAME_API AFloorA : public AActor
{
	GENERATED_BODY()
	
public:	
	AFloorA();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* MeshComponent;


};
