// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponTemplateBase.h"

bool AWeaponTemplateBase::Fire()
{
	if (!bCanFire) return false;
	if (CheckAmmo())
	{
		PlayEffects();
		ProcessFire();
		UpdateAmmo();
		Recoil();
		Super::Fire();
		return true;
	}
	return false;
}

void AWeaponTemplateBase::BeginPlay()
{
	Super::BeginPlay();
	Mesh->OnComponentBeginOverlap.AddDynamic(this, &AWeaponTemplateBase::OnOverlapBegin);	

}

void AWeaponTemplateBase::Recoil_Implementation()
{
	NowRecoil += RecoilPower;
}

void AWeaponTemplateBase::UpdateAmmo_Implementation()
{
	CurrentAmmo -= AmmoPerFire;
}

bool AWeaponTemplateBase::CheckAmmo_Implementation()
{
	return AmmoPerFire <= CurrentAmmo;
}

void AWeaponTemplateBase::Reload_Implementation()
{
	CurrentAmmo = MaxAmmo;
}
