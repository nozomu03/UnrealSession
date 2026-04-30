// Copyright Epic Games, Inc. All Rights Reserved.

#include "UnrealSessionCharacter.h"

#include "BaseGunActor.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/DamageEvents.h"
#include "FireDamageType.h"
#include "SGGunActor.h"
#include "UnrealSession.h"
#include "Kismet/KismetSystemLibrary.h"
DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AUnrealSessionCharacter

void AUnrealSessionCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor)
	{
		if (OtherActor->ActorHasTag("Weapon"))
		{
			if (ABaseGunActor* GunActor = Cast<ABaseGunActor>(OtherActor))
			{
				GunActor->SetAttached(true);
				AttachedActor = GunActor;
				GunActor->AttachToComponent
				(
					this->GetMesh(),
					FAttachmentTransformRules::SnapToTargetIncludingScale,
					FName("hand_r_Socket")
				);
				GunActor->SetColliderState(false);
			}
		}
	}
}

AUnrealSessionCharacter::AUnrealSessionCharacter()
{
	// Set size for collision capsule
	Collider = GetCapsuleComponent();
	Collider->InitCapsuleSize(42.f, 96.0f);
	Collider->OnComponentBeginOverlap.AddDynamic(this, &AUnrealSessionCharacter::OnOverlapBegin);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	// USpringArmComponent* SpringArm =  GetComponentByClass<USpringArmComponent>();
	// SpringArm->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = true;
	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

//////////////////////////////////////////////////////////////////////////
// Input

void AUnrealSessionCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* PS = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			PS->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AUnrealSessionCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
		// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUnrealSessionCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUnrealSessionCharacter::Look);
		
		EnhancedInputComponent->BindAction(ShotAction, ETriggerEvent::Triggered, this, &AUnrealSessionCharacter::Shot);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AUnrealSessionCharacter::SetSpringArmRotate(float Pitch)
{
	if (CameraBoom)
	{
		float Yaw2 = CameraBoom->GetRelativeRotation().Pitch + Pitch;
		MYLOG("%f", Yaw2);
		AddControllerPitchInput(Pitch * -1);
	}
}

void AUnrealSessionCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AUnrealSessionCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AUnrealSessionCharacter::Shot(const FInputActionValue& Value)
{
	if (AttachedActor)
	{
		if (AttachedActor->GetCanShoot())
		{
			SetSpringArmRotate(AttachedActor->GetRecoil()/2);
		}
		if (AttachedActor->IsA(ASGGunActor::StaticClass()))
		{
			if (ASGGunActor* ShotGunActor = Cast<ASGGunActor>(AttachedActor))
			{
				AttachedActor->Shot(GetActorLocation() + GetActorForwardVector() * 2000.f);
			}
		}
	}
	else
	{
		MYLOG("No Weapon");
	}
}

float AUnrealSessionCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
                                          AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	const UFireDamageType* FireDamage
	= DamageEvent.DamageTypeClass->GetDefaultObject<UFireDamageType>();
	if (FireDamage)
	{
		ActualDamage *= (1.f + FireDamage->ArmorPenetration);
		UE_LOG(LogTemp, Warning, TEXT("Damage by world"));
	}
	if (EventInstigator)
	{
		UE_LOG(LogTemp, Warning, TEXT("Damage by actor"));
	}
	return ActualDamage;
}

void AUnrealSessionCharacter::BeginPlay()
{
	Super::BeginPlay();
	CameraBoom->bUsePawnControlRotation = true;
	bCameraRecoil = false;
	
}
