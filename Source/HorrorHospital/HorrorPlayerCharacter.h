// HorrorPlayerCharacter.h
// First-person player for the horror game: WASD movement, mouse look,
// and a flashlight the player does NOT have at the start.
// Call GiveFlashlight() when the player picks it up, then F toggles it.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HorrorPlayerCharacter.generated.h"

class UCameraComponent;
class USpotLightComponent;

UCLASS()
class HORRORHOSPITAL_API AHorrorPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHorrorPlayerCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Called by the flashlight pickup when the player touches it.
	UFUNCTION(BlueprintCallable, Category = "Flashlight")
	void GiveFlashlight();

	UFUNCTION(BlueprintCallable, Category = "Flashlight")
	bool HasFlashlight() const { return bHasFlashlight; }

protected:
	virtual void BeginPlay() override;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void ToggleFlashlight();

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, Category = "Flashlight")
	USpotLightComponent* Flashlight;

	UPROPERTY(EditAnywhere, Category = "Flashlight")
	float FlashlightIntensity = 800.0f;

	bool bHasFlashlight = false;
	bool bFlashlightOn = false;
};
