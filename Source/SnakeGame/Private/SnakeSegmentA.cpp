// Fill out your copyright notice in the Description page of Project Settings.

#include "SnakeSegmentA.h"

// ========== CONSTRUCTOR ==========

ASnakeSegmentA::ASnakeSegmentA()
{
	PrimaryActorTick.bCanEverTick = false;

	// Create and setup mesh component
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
}
