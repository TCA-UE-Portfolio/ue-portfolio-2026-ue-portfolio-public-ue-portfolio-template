#include "RotatingBar.h"
#include "GameFramework/RotatingMovementComponent.h"

ARotatingBar::ARotatingBar()
{
	PrimaryActorTick.bCanEverTick = false;

	Pivot = CreateDefaultSubobject<USceneComponent>(TEXT("Pivot"));
	SetRootComponent(Pivot);

	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
}

void ARotatingBar::BeginPlay()
{
	Super::BeginPlay();

	RotatingMovement->RotationRate = RotationRate;
}
