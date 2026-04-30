// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun/SGGunActor.h"

#include "Bullet.h"
#include "BulletPoolComponent.h"
#include "GunGameStateBase.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

ASGGunActor::ASGGunActor()
{
	RecoilPower = 5.f;
	FireRate = .5f;
}

void ASGGunActor::Shot(FVector CharacterLocation)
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
						float Yaw = -10.f;
						for (int i = 0; i < 3; i++)
						{
							if (ABullet* NowBullet = Component->BorrowBullet(EAmmoType::Type_Shotgun))
							{
								NowBullet->Awake(EndLocation, Yaw);
								Yaw += 10.f;
							}
							
						}
					}		
				}
			}
			GetWorldTimerManager().SetTimer(RecoilTimer,this, &ASGGunActor::RecoilTimerCallback,0.1f, true);
			GetWorldTimerManager().SetTimer(FireRateTimer, this, &ASGGunActor::FireRateTimerCallback, FireRate);
		}
	}
}

void ASGGunActor::Reload()
{
	Super::Reload();
}

void ASGGunActor::Recoil()
{
	Super::Recoil();
}
