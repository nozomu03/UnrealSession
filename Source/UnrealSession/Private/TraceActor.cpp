// Fill out your copyright notice in the Description page of Project Settings.


#include "TraceActor.h"
#include "TestDamageType.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "FireDamageType.h"

// Sets default values
ATraceActor::ATraceActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATraceActor::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ATraceActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	StartAsyncTrace();
}

void ATraceActor::StartAsyncTrace()
{
	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.WorldDynamic = ECR_Block;
	FTraceDelegate TraceDelegate;
	TraceDelegate.BindUObject(this, &ATraceActor::EndAsyncTrace);
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.bTraceComplex = false;
	GetWorld()->AsyncLineTraceByChannel
	(
		EAsyncTraceType::Multi,
		GetActorLocation(),
		GetActorForwardVector() * 1000.f + GetActorLocation(),
		ECC_Visibility,
		QueryParams,
		ResponseParams,
		&TraceDelegate
	);
}

void ATraceActor::EndAsyncTrace(const FTraceHandle& Handle, FTraceDatum& Data)
{
	for (const FHitResult& HitResult : Data.OutHits)
	{
		AActor* HitActor = HitResult.GetActor();
		if (GEngine && HitActor)
		{
			GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Green, FString::Printf(TEXT("Hit Actor: %s"), *HitActor->GetName()));
		}
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 20.f, 12, FColor::Green, false, 2.f);
		
		UGameplayStatics::ApplyPointDamage
		(
			HitActor, 
			50.f, 
			GetActorForwardVector(), 
			HitResult, 
			GetInstigatorController(), 
			this,
			UTestDamageType::StaticClass()
		);
	}
}

