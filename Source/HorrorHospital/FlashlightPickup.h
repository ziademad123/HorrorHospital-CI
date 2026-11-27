// FlashlightPickup.h
// A small actor that sits in the level. When the player walks into it,
// it hands over the flashlight and removes itself.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlashlightPickup.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UCLASS()
class HORRORHOSPITAL_API AFlashlightPickup : public AActor
{
	GENERATED_BODY()

public:
	AFlashlightPickup();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	USphereComponent* Trigger;

	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);
};
