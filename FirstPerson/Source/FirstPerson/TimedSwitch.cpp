#include "TimedSwitch.h"
#include "Activatable.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Materials/MaterialInstanceDynamic.h"

ATimedSwitch::ATimedSwitch()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ATimedSwitch::BeginPlay()
{
	Super::BeginPlay();

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ATimedSwitch::HandleTriggerBeginOverlap);

	TArray<UStaticMeshComponent*> Meshes;
	GetComponents<UStaticMeshComponent>(Meshes);
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		if (Mesh->GetMaterial(0))
		{
			TintedMaterials.Add(Mesh->CreateAndSetMaterialInstanceDynamic(0));
		}
	}

	ApplyColor(InactiveColor);
}

void ATimedSwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RemainingTime -= DeltaTime;
	if (RemainingTime <= 0.0f)
	{
		Deactivate();
	}
}

void ATimedSwitch::Activate()
{
	const bool bWasActive = IsActive();

	RemainingTime = Duration;
	SetActorTickEnabled(true);

	if (!bWasActive)
	{
		ApplyColor(ActiveColor);
		SetTargetsActive(true);
		OnStateChanged.Broadcast(true);
	}
}

bool ATimedSwitch::IsActive() const
{
	return RemainingTime > 0.0f;
}

float ATimedSwitch::GetRemainingTime() const
{
	return FMath::Max(RemainingTime, 0.0f);
}

float ATimedSwitch::GetRemainingFraction() const
{
	return FMath::Clamp(RemainingTime / Duration, 0.0f, 1.0f);
}

void ATimedSwitch::HandleTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<ACharacter>(OtherActor))
	{
		Activate();
	}
}

void ATimedSwitch::Deactivate()
{
	RemainingTime = 0.0f;
	SetActorTickEnabled(false);
	ApplyColor(InactiveColor);
	SetTargetsActive(false);
	OnStateChanged.Broadcast(false);
}

void ATimedSwitch::SetTargetsActive(bool bNewActive)
{
	for (AActor* Target : Targets)
	{
		if (IActivatable* Activatable = Cast<IActivatable>(Target))
		{
			Activatable->SetActive(bNewActive);
		}
	}
}

void ATimedSwitch::ApplyColor(const FLinearColor& Color)
{
	for (UMaterialInstanceDynamic* Material : TintedMaterials)
	{
		Material->SetVectorParameterValue(ColorParameterName, Color);
	}

	OnColorChanged(Color);
}
