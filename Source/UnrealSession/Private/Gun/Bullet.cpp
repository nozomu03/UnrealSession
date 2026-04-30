// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun/Bullet.h"

#include "BulletPoolComponent.h"
#include "GunGameStateBase.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "UnrealSession/UnrealSession.h"

// Sets default values
ABullet::ABullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 3000.f;
	ProjectileMovement->MaxSpeed = 3000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->bAutoActivate = false;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(RootComponent);
	
	
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();

}


void ABullet::Awake(FVector Direction)
{
	SpawnLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
	SetActorLocation(SpawnLocation + GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorForwardVector()*200.f);
	Direction = (Direction - GetActorLocation()).GetSafeNormal();
	ProjectileMovement->SetUpdatedComponent(RootComponent);
	ProjectileMovement->SetActive(true);
	
	ProjectileMovement->Velocity = ProjectileMovement->InitialSpeed * Direction;
	SetActorRotation(ProjectileMovement->Velocity.Rotation());
	GetWorld()->GetTimerManager().SetTimer(ReturnTimer, this, &ABullet::ReturnPool, 2.f);
}

void ABullet::Awake(FVector Direction, float Spread)
{
	SpawnLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
	SetActorLocation(SpawnLocation + GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorForwardVector()*200.f);
	Direction = (Direction - GetActorLocation()).GetSafeNormal();
	FRotator BulletRotate = FRotator(0, Spread, 0); 
	Direction = BulletRotate.RotateVector(Direction);
	ProjectileMovement->SetUpdatedComponent(RootComponent);
	ProjectileMovement->SetActive(true);
	
	ProjectileMovement->Velocity = ProjectileMovement->InitialSpeed * Direction;
	SetActorRotation(ProjectileMovement->Velocity.Rotation());
	GetWorld()->GetTimerManager().SetTimer(ReturnTimer, this, &ABullet::ReturnPool, 2.f);

}

void ABullet::ReturnPool()
{
	if (AGameStateBase* State = GetWorld()->GetGameState())
	{
		if (AGunGameStateBase* NowState = Cast<AGunGameStateBase>(State))
		{
			if (UBulletPoolComponent* Component = NowState->GetComponentByClass<UBulletPoolComponent>())
			{
				ProjectileMovement->bRotationFollowsVelocity = true;
				ProjectileMovement->bShouldBounce = false;
				ProjectileMovement->bAutoActivate = false;
				ProjectileMovement->SetActive(false);
				Component->ReturnBullet(AmmoType, this);
			}
		}
	}
}

void ABullet::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	UE_LOG(LogTemp, Warning, TEXT("Bullet Destroyed Reason: %d"), (int32)EndPlayReason);
}

// Called every frame
void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABullet::Destroyed()
{
	Super::Destroyed();
	UE_LOG(LogTemp, Warning, TEXT("Bullet Destroyed"));

}

