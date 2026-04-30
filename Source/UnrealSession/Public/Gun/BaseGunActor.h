// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseGunActor.generated.h"

class UInputMappingContext;
class UBoxComponent;

UCLASS(Abstract)
class UNREALSESSION_API ABaseGunActor : public AActor
{
	GENERATED_BODY()
	
public:
	ABaseGunActor();	

protected:
	UPROPERTY(VisibleAnywhere, Category = "Weapon | Components")
	USceneComponent* SceneComponent;
	UPROPERTY(VisibleAnywhere, Category = "Weapon | Components")
	UBoxComponent* Collider;
	UPROPERTY(VisibleAnywhere, Category = "Weapon | Components")
	UStaticMeshComponent* Mesh;
	// Called when the game starts or when spawned
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	FName GunId;
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	FText GunName;
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	int BulletLoadCount;
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	float ReloadTime;
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	float RecoilPower;
	UPROPERTY(EditAnywhere, Category= "Weapon | Properties")
	float FireRate;

	UPROPERTY(EditAnywhere, Category= "Weapon | Debug")
	float BulletDamage;
	UPROPERTY(VisibleAnywhere, Category= "Weapon | Debug")
	float NowRecoil;
	UPROPERTY(VisibleAnywhere, Category= "Weapon | Debug")
	bool bAttached;
	UPROPERTY(VisibleAnywhere, Category= "Weapon | Debug")
	bool bCanShoot;
	UPROPERTY(VisibleAnywhere, Category= "Weapon | Debug")
	int RemainBullets;
	UPROPERTY(VisibleAnywhere, Category= "Weapon | Debug")
	FHitResult HittedActor;
	
	FTimerHandle RecoilTimer;
	FTimerHandle FireRateTimer;
	virtual void BeginPlay() override;
	void RecoilTimerCallback();
	void FireRateTimerCallback();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaSeconds) override;
	virtual void Shot(FVector CharacterLocation);
	virtual void Reload();
	virtual void Recoil();
	virtual void CalcDamage();
	virtual void SetAttached(bool bNowAttached);
	virtual void SetColliderState(bool bColliderState);
	virtual float GetRecoil();
	virtual bool GetCanShoot();
	// Sets default values for this actor's properties
};
