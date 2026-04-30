// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseGunActor.h"

#include "Bullet.h"
#include "BulletPoolComponent.h"
#include "GunGameStateBase.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealSession/UnrealSession.h"
#include "UnrealSession/UnrealSessionCharacter.h"

// Sets default values
ABaseGunActor::ABaseGunActor()
{
	PrimaryActorTick.bCanEverTick = true;
	SceneComponent = CreateDefaultSubobject<USceneComponent>("SceneComponent");
	RootComponent = SceneComponent;
	Collider = CreateDefaultSubobject<UBoxComponent>(FName("Collider"));
	Collider->SetupAttachment(RootComponent);
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	Mesh->SetupAttachment(RootComponent);
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	this->Tags.Add("Weapon");
	bCanShoot = true;
	
}

void ABaseGunActor::BeginPlay()
{
	Super::BeginPlay();
	MYLOG("Start!");
}

void ABaseGunActor::RecoilTimerCallback()
{
	NowRecoil = FMath::Max(0, NowRecoil - 5.f);
	if (NowRecoil < 0.f)
	{
		GetWorldTimerManager().ClearTimer(RecoilTimer);
	}
}

void ABaseGunActor::FireRateTimerCallback()
{
	bCanShoot = true;
}

void ABaseGunActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ABaseGunActor::Shot(FVector CharacterLocation)
{
	if (bCanShoot)
	{
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			// FVector CamLocation;
			// FRotator CamRotation;
			// PC->GetPlayerViewPoint(CamLocation, CamRotation);
			FVector EndLocation = FVector(CharacterLocation.X, CharacterLocation.Y, CharacterLocation.Z + NowRecoil);
			TArray<AActor*> IgnoreActors;
			IgnoreActors.Add(PC->GetCharacter());;
			IgnoreActors.Add(this);
		
			UKismetSystemLibrary::LineTraceSingle
			(
				GetWorld(),
				GetActorLocation(),
				EndLocation,
				TraceTypeQuery1,
				false,
				IgnoreActors,
				EDrawDebugTrace::ForDuration,
				HittedActor,
				true,
				FLinearColor::Green,
				FLinearColor::Red
			);
			Recoil();
			bCanShoot = false;
			if (AGameStateBase* State = GetWorld()->GetGameState() )
			{
				if (AGunGameStateBase* NowState = Cast<AGunGameStateBase>(State))
				{
					if (UBulletPoolComponent* Component = NowState->GetComponentByClass<UBulletPoolComponent>())
					{
						if (ABullet* NowBullet = Component->BorrowBullet(EAmmoType::Type_Shotgun))
						{
							NowBullet->Awake(EndLocation);
							
						}
					}		
				}
			}
			GetWorldTimerManager().SetTimer(RecoilTimer,this, &ABaseGunActor::RecoilTimerCallback,0.1f, true);
			GetWorldTimerManager().SetTimer(FireRateTimer, this, &ABaseGunActor::FireRateTimerCallback, FireRate);
		}
	}
}

void ABaseGunActor::Reload()
{
}

void ABaseGunActor::Recoil()
{
	NowRecoil += RecoilPower;
}


void ABaseGunActor::CalcDamage()
{
}

void ABaseGunActor::SetAttached(bool bNowAttached)
{
	this->bAttached = bNowAttached;
}

void ABaseGunActor::SetColliderState(bool bColliderState)
{
	if (bColliderState)
	{
		Collider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	else
	{
		Collider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

float ABaseGunActor::GetRecoil()
{
	return RecoilPower;
}

bool ABaseGunActor::GetCanShoot()
{
	return bCanShoot;
}

