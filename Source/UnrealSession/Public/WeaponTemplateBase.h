// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "WeaponTemplateBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREALSESSION_API AWeaponTemplateBase : public AWeaponBase
{
	GENERATED_BODY()

public:
	virtual bool Fire() override;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Reload();
protected:
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION(BlueprintNativeEvent)
	bool CheckAmmo();
	
	UFUNCTION(BlueprintImplementableEvent)
	void ProcessFire();
	UFUNCTION(BlueprintNativeEvent)
	void Recoil();
	UFUNCTION(BlueprintImplementableEvent)
	void PlayEffects();
	UFUNCTION(BlueprintNativeEvent)
	void UpdateAmmo();

	
};
