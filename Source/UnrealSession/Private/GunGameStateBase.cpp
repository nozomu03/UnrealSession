// Fill out your copyright notice in the Description page of Project Settings.


#include "GunGameStateBase.h"

#include "BulletPoolComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

AGunGameStateBase::AGunGameStateBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(RootComponent);
	BulletPoolComponent = CreateDefaultSubobject<UBulletPoolComponent>("BulletPoolComponent");
}
