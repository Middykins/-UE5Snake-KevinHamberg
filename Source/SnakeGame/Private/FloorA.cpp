// Fill out your copyright notice in the Description page of Project Settings.


#include "FloorA.h"
#include "SnakeDataTable.h"
#include "LevelMan.h"

AFloorA::AFloorA()
{
	PrimaryActorTick.bCanEverTick = false;
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

void AFloorA::BeginPlay()
{
	Super::BeginPlay();
	
	MeshComponent->SetWorldScale3D(L_SIZE / 100.0f);
}

