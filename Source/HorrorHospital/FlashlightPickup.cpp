// FlashlightPickup.cpp

#include "FlashlightPickup.h"
#include "HorrorPlayerCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "UObject/ConstructorHelpers.h"

AFlashlightPickup::AFlashlightPickup()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	// A plain cylinder from the engine's basic shapes as a placeholder look.
	// Swap it for a real flashlight mesh later from the Details panel.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (MeshAsset.Succeeded())
	{
		Mesh->SetStaticMesh(MeshAsset.Object);
		Mesh->SetWorldScale3D(FVector(0.2f, 0.2f, 0.5f));
	}

	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Mesh);
	Trigger->SetSphereRadius(120.0f);
}

void AFlashlightPickup::BeginPlay()
{
	Super::BeginPlay();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AFlashlightPickup::OnOverlapBegin);
}

void AFlashlightPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AHorrorPlayerCharacter* Player = Cast<AHorrorPlayerCharacter>(OtherActor);
	if (Player)
	{
		Player->GiveFlashlight();
		Destroy();
	}
}
