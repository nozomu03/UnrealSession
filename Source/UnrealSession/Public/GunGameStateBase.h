// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GunGameStateBase.generated.h"

class UBulletPoolComponent;
class UProjectileMovementComponent;
/**
 * 
 */
UCLASS()
class UNREALSESSION_API AGunGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
public:
	AGunGameStateBase();
protected:
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* StaticMesh;
	UPROPERTY(EditAnywhere)
	UBulletPoolComponent* BulletPoolComponent;
};
