// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class UArrowComponent;

UCLASS()
class UNREALSESSION_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 AmmoPerFire;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecoilPower;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	float NowRecoil;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 CurrentAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RoF;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Range;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamagePerHit;
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	bool bCanFire;
	
	UPROPERTY(BlueprintReadWrite)
	FTimerHandle FireHandle;
	UPROPERTY(BlueprintReadWrite)
	FTimerHandle RecoilHandle;
	
	UFUNCTION()
	void OnEndFireTimer();
	UFUNCTION()
	void OnEndRecoilTimer();
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> FirePoint;
	
	UFUNCTION(BlueprintCallable)
	virtual bool Fire();
	UFUNCTION(BlueprintCallable)
	void SetCollider(bool Activate);
	
	bool GetCanShot();
	float GetNowRecoil();
	
};
