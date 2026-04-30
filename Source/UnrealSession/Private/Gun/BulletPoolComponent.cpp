// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun/BulletPoolComponent.h"

#include "AmmoType.h"
#include "Bullet.h"
#include "SGGunActor.h"
#include "UnrealSession/UnrealSession.h"
// Sets default values for this component's properties
UBulletPoolComponent::UBulletPoolComponent()
{
	
}

void UBulletPoolComponent::BeginPlay()
{
	Super::BeginPlay();
	FString _Tmp = GetOwner()->GetName();
	InitializeBullet();
}

void UBulletPoolComponent::InitializeBullet()
{
	UWorld* World = GetWorld();
	if (World)
	{
		FActorSpawnParameters SpawnParams;
		// ⭐ 중요: 충돌 무시하고 무조건 생성
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Owner = GetOwner();
		for (int i = 0; i < 50; i++)
		{
			ABullet* NewBullet = World->SpawnActor<ABullet>(Bullet, FVector::Zero(), FRotator::ZeroRotator, SpawnParams);			
			if (NewBullet)
			{
				NewBullet->SetActorHiddenInGame(true);
				NewBullet->SetActorEnableCollision(false);
				NewBullet->SetActorTickEnabled(false);
				SG_Pool.Add(NewBullet);
				UE_LOG(LogTemp, Log, TEXT("Successfully added bullet %d to pool"), i);
			}
			else
			{
				MYLOG("Something wrong in bullet spawn!");
			}
		}
	}else
	{
		MYLOG("Something wrong get world!");
	}

}

ABullet* UBulletPoolComponent::BorrowBullet(EAmmoType NowType)
{
	ABullet* BorrowBullet = nullptr;
	if (NowType == EAmmoType::Type_Shotgun)
	{
		if (!SG_Pool.IsEmpty())
		{
			BorrowBullet = SG_Pool.Last();
			SG_Pool.Pop(false);
			BorrowBullet->SetActorHiddenInGame(false);
			BorrowBullet->SetActorEnableCollision(true);
			BorrowBullet->SetActorTickEnabled(true);
		}
	}
	return BorrowBullet;
}

void UBulletPoolComponent::ReturnBullet(EAmmoType NowType, ABullet* BorrowBullet)
{
	if (NowType == EAmmoType::Type_Shotgun)
	{
		BorrowBullet->SetActorLocation(FVector::Zero());
		BorrowBullet->SetActorHiddenInGame(true);
		BorrowBullet->SetActorEnableCollision(false);
		BorrowBullet->SetActorTickEnabled(false);

		SG_Pool.Add(BorrowBullet);
	}	
}

