// Fill out your copyright notice in the Description page of Project Settings.


#include "DetectorComponent.h"

#include "Components/SphereComponent.h"
#include "UnrealSession/UnrealSession.h"

void UDetectorComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("Player"))
	{
		bPlayerInRadius = true;
	}
}

void UDetectorComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->ActorHasTag("Player"))
	{
		bPlayerInRadius = false;
		if (bPlayerDetected)
		{
			DynamicMaterial->SetVectorParameterValue(ColorName, FLinearColor::White);
			bPlayerDetected = false;	
		}
	}

}

// Sets default values for this component's properties
UDetectorComponent::UDetectorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}

void UDetectorComponent::OnEndTrace(const FTraceHandle& TraceHandle, FTraceDatum& TraceDatum)
{
	if (TraceDatum.OutHits.Num() > 0)
	{
		FHitResult HitResult = TraceDatum.OutHits[0]; 
		if (HitResult.GetActor()->ActorHasTag("Player"))
		{
			if (!bPlayerDetected)
			{
				DynamicMaterial->SetVectorParameterValue(ColorName, FLinearColor::Red);
				bPlayerDetected = true;
			}
		}
		else
		{
			if (bPlayerDetected)
			{
				DynamicMaterial->SetVectorParameterValue(ColorName, FLinearColor::White);
				bPlayerDetected = false;
			}
		}
		
	}
	bCanTrace = true;
}


// Called when the game starts
void UDetectorComponent::BeginPlay()
{
	Super::BeginPlay();
	Collider = GetOwner()->GetComponentByClass<USphereComponent>();
	Collider->OnComponentBeginOverlap.AddDynamic(this, &UDetectorComponent::OnOverlapBegin);
	Collider->OnComponentEndOverlap.AddDynamic(this, &UDetectorComponent::OnOverlapEnd);
	StaticMesh = GetOwner()->GetComponentByClass<UStaticMeshComponent>();
	DynamicMaterial = StaticMesh->CreateDynamicMaterialInstance(0);
	OnEndTrace_Delegate.BindUObject(this, &UDetectorComponent::OnEndTrace);
	// ...
	bCanTrace = true;
	DynamicMaterial->SetVectorParameterValue(ColorName, FLinearColor::White);
}


void UDetectorComponent::TraceStart()
{
	if (bCanTrace)
	{
		bCanTrace = false;
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(GetOwner());
		GetWorld()->AsyncLineTraceByChannel
		(
			EAsyncTraceType::Multi,
			GetOwner()->GetActorLocation(),
			GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation(),
			ECollisionChannel::ECC_Visibility,
			CollisionParams,
			FCollisionResponseParams::DefaultResponseParam,
			&OnEndTrace_Delegate
		);
		DrawDebugLine(GetWorld(), GetOwner()->GetActorLocation(), GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation(), FColor::Green);
	}
}

// Called every frame
void UDetectorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (bPlayerInRadius)
	{
		TraceStart();
	}
	// ...
}

