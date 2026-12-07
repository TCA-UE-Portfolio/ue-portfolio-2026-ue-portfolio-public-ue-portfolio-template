#include "ActivationRelay.h"

AActivationRelay::AActivationRelay()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AActivationRelay::SetActive(bool bNewActive)
{
	ActiveSources = FMath::Max(ActiveSources + (bNewActive ? 1 : -1), 0);

	for (AActor* Target : Targets)
	{
		if (IActivatable* Activatable = Cast<IActivatable>(Target))
		{
			Activatable->SetActive(ActiveSources > 0);
		}
	}
}
