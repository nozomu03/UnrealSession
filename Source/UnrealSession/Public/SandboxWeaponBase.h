// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "SandboxWeaponBase.generated.h"

/**
 * 
 */
UCLASS()
class UNREALSESSION_API ASandboxWeaponBase : public AWeaponBase
{
	GENERATED_BODY()
public:
	virtual bool Fire() override;
	UFUNCTION(BlueprintImplementableEvent)
	bool SandBoxFire();
protected:
	UFUNCTION(BlueprintCallable)
	void Reload();
	UFUNCTION(BlueprintCallable)
	bool CheckAmmo();
	UFUNCTION(BlueprintCallable)
	void LinetraceOneShot(FVector Direction);
	UFUNCTION(BlueprintCallable)
	void PlaySound(USoundBase* Sound);
	UFUNCTION(BlueprintCallable)
	void UpdateAmmo();
};
