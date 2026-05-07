// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AmmoType.h"
#include "Components/ActorComponent.h"
#include "BulletPoolComponent.generated.h"


class ABaseGunActor;
class ABullet;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UNREALSESSION_API UBulletPoolComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBulletPoolComponent();
	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere, Category = "Bullet")
	TSubclassOf<ABullet> Bullet;
	// Called when the game starts
	UPROPERTY(EditAnywhere, Category="Bullet Pool")
	TArray<ABullet*> SG_Pool;
	
	void InitializeBullet();
	
public:	
	UFUNCTION(BlueprintCallable)
	ABullet* BorrowBullet(EAmmoType NowType);
	void ReturnBullet(EAmmoType NowType, ABullet* BorrowBullet);
};
