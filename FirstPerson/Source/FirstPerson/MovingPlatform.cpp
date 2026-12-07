#include "MovingPlatform.h"
#include "Components/StaticMeshComponent.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	SetRootComponent(PlatformMesh);
	PlatformMesh->SetMobility(EComponentMobility::Movable);
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	EndLocation = GetActorTransform().TransformPosition(TargetOffset);
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (WaitRemaining > 0.0f)
	{
		WaitRemaining -= DeltaTime;
		return;
	}

	if (bPingPong && !bActive)
	{
		return;
	}

	const FVector Target = ResolveTarget();
	const FVector NewLocation = FMath::VInterpConstantTo(GetActorLocation(), Target, DeltaTime, Speed);
	SetActorLocation(NewLocation);

	if (bPingPong && NewLocation.Equals(Target))
	{
		bMovingToEnd = !bMovingToEnd;
		WaitRemaining = WaitTime;
	}
}

void AMovingPlatform::SetActive(bool bNewActive)
{
	bActive = bNewActive;
}

FVector AMovingPlatform::ResolveTarget() const
{
	if (bPingPong)
	{
		return bMovingToEnd ? EndLocation : StartLocation;
	}

	return bActive ? EndLocation : StartLocation;
}