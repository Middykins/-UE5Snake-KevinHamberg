// Fill out your copyright notice in the Description page of Project Settings.


#include "WallA.h"

// Sets default values
AWallA::AWallA()
{
	PrimaryActorTick.bCanEverTick = false;
		
	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	RootComponent = CollisionComponent;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
}

void AWallA::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionComponent->SetBoxExtent(WallSize / 2);
	MeshComponent->SetWorldScale3D(WallSize / 100.0f);
}

