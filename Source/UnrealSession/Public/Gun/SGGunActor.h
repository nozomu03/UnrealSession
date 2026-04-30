// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gun/BaseGunActor.h"
#include "SGGunActor.generated.h"

/**
 * 
 */
UCLASS()
class UNREALSESSION_API ASGGunActor : public ABaseGunActor
{
	GENERATED_BODY()
public:
	ASGGunActor();
protected:
	virtual void Shot(FVector CharacterLocation) override;
	virtual void Reload() override;
	virtual void Recoil() override;
};
