// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AmmoType.h"
#include "GameFramework/Actor.h"
#include "Bullet.generated.h"

class UProjectileMovementComponent;

UCLASS()
class UNREALSESSION_API ABullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABullet();

protected:
	UPROPERTY(VisibleAnywhere)
	UProjectileMovementComponent* ProjectileMovement;
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* StaticMesh;
	UPROPERTY(VisibleAnywhere)
	EAmmoType AmmoType;
	UPROPERTY(VisibleAnywhere)
	FVector SpawnLocation;
	
	FTimerHandle ReturnTimer;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void ReturnPool();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:	
	// Called every frame	
	UFUNCTION(BlueprintCallable)
	void Awake(FVector Direction, float Spread = 0);
	virtual void Tick(float DeltaTime) override;
	virtual void Destroyed() override;

};
