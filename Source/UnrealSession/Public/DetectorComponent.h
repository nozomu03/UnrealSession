// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DetectorComponent.generated.h"


class USphereComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UNREALSESSION_API UDetectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	// Sets default values for this component's properties
	UDetectorComponent();

protected:
	void OnEndTrace(const FTraceHandle& TraceHandle, FTraceDatum& TraceDatum);
	// Called when the game starts
	virtual void BeginPlay() override;
	UPROPERTY()
	USphereComponent* Collider;
	UPROPERTY()
	UStaticMeshComponent* StaticMesh;
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;
	UPROPERTY(VisibleAnywhere)
	bool bPlayerInRadius;
	UPROPERTY(VisibleAnywhere)
	bool bPlayerDetected;
	UPROPERTY(VisibleAnywhere)
	bool bCanTrace;
	
	FTraceDelegate OnEndTrace_Delegate;
	FName ColorName = FName(TEXT("Color"));
	
	
	void TraceStart();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
