#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SnakeDataTable.generated.h"


static const FVector L_SIZE = FVector(4000.0f, 4000.00f, 100.0f);

USTRUCT(BlueprintType)
struct FSnakeDataTable : public FTableRowBase
{
	GENERATED_BODY()


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Id = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SizeUp = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StepTime = 0.2f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ExtraWalls = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NextStage = 50;

	

	
};