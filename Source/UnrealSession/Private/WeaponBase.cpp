// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponBase.h"

#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"

// Sets default values
AWeaponBase::AWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	FirePoint = CreateDefaultSubobject<UArrowComponent>(TEXT("FirePoint"));
	FirePoint->SetupAttachment(RootComponent);
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	
	AmmoPerFire = 1;
	RecoilPower = 1.f;
	NowRecoil = 0.f;
	MaxAmmo = 12;
	CurrentAmmo= MaxAmmo;

	RoF = 1.f;
	bCanFire = true;
	Range = 1000.f;
	DamagePerHit = 100.f;

}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	CurrentAmmo = MaxAmmo;
	this->Tags.Add(FName("Weapon"));
	Super::BeginPlay();
}

void AWeaponBase::OnEndFireTimer()
{
	GetWorldTimerManager().ClearTimer(FireHandle);
	bCanFire = true;
}

void AWeaponBase::OnEndRecoilTimer()
{
	NowRecoil = FMath::Max(0, NowRecoil - 5.f);
	if (NowRecoil < 0.f)
	{
		GetWorldTimerManager().ClearTimer(RecoilHandle);
	}

}

// Called every frame
void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool AWeaponBase::Fire()
{
	bCanFire = false;
	GetWorldTimerManager().SetTimer(FireHandle, this, &AWeaponBase::OnEndFireTimer, 1.f / RoF, false);
	GetWorldTimerManager().SetTimer(RecoilHandle, this, &AWeaponBase::OnEndRecoilTimer, .1f, true);
	return true;
}

void AWeaponBase::SetCollider(bool Activate)
{
	if (Activate)
	{
		Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

bool AWeaponBase::GetCanShot()
{
	return bCanFire;
}

float AWeaponBase::GetNowRecoil()
{
	return RecoilPower;
}

