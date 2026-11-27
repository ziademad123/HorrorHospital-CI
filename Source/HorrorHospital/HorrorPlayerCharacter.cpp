// HorrorPlayerCharacter.cpp

#include "HorrorPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/SpotLightComponent.h"

AHorrorPlayerCharacter::AHorrorPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// The whole body turns with the mouse, so W always means "where I look".
	bUseControllerRotationYaw = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetRootComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f)); // eye height
	FirstPersonCamera->bUsePawnControlRotation = true;

	Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
	Flashlight->SetupAttachment(FirstPersonCamera);
	Flashlight->SetRelativeLocation(FVector(30.0f, 15.0f, -10.0f)); // held beside the camera
	Flashlight->Intensity = FlashlightIntensity;
	Flashlight->InnerConeAngle = 12.0f;
	Flashlight->OuterConeAngle = 32.0f;
	Flashlight->AttenuationRadius = 2500.0f;
	Flashlight->SetVisibility(false); // off until it is found
}

void AHorrorPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	Flashlight->SetVisibility(false);
}

void AHorrorPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AHorrorPlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AHorrorPlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &AHorrorPlayerCharacter::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &AHorrorPlayerCharacter::LookUp);

	PlayerInputComponent->BindAction("ToggleFlashlight", IE_Pressed, this, &AHorrorPlayerCharacter::ToggleFlashlight);
}

void AHorrorPlayerCharacter::MoveForward(float Value)
{
	if (FMath::IsNearlyZero(Value)) return;
	const FRotator YawRotation(0.0f, GetControlRotation().Yaw, 0.0f);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void AHorrorPlayerCharacter::MoveRight(float Value)
{
	if (FMath::IsNearlyZero(Value)) return;
	const FRotator YawRotation(0.0f, GetControlRotation().Yaw, 0.0f);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}

void AHorrorPlayerCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void AHorrorPlayerCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void AHorrorPlayerCharacter::GiveFlashlight()
{
	if (bHasFlashlight) return;
	bHasFlashlight = true;
	bFlashlightOn = true;
	Flashlight->SetVisibility(true);
}

void AHorrorPlayerCharacter::ToggleFlashlight()
{
	if (!bHasFlashlight) return; // nothing to toggle before the pickup
	bFlashlightOn = !bFlashlightOn;
	Flashlight->SetVisibility(bFlashlightOn);
}
