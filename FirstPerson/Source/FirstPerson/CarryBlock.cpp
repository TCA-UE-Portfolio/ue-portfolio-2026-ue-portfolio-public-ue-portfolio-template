#include "CarryBlock.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

uint64 ACarryBlock::LastActionFrame = 0;

namespace
{
	constexpr float CubeEdgeLength = 100.0f;
	constexpr float BlockSize = 60.0f;
	constexpr float BlockMassKg = 20.0f;
}

ACarryBlock::ACarryBlock()
{
	PrimaryActorTick.bCanEverTick = true;

	BlockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh"));
	SetRootComponent(BlockMesh);
	BlockMesh->SetRelativeScale3D(FVector(BlockSize / CubeEdgeLength));
	BlockMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	BlockMesh->SetGenerateOverlapEvents(true);
	BlockMesh->SetSimulatePhysics(true);
	BlockMesh->SetMassOverrideInKg(NAME_None, BlockMassKg);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		BlockMesh->SetStaticMesh(CubeFinder.Object);
	}
}

void ACarryBlock::BeginPlay()
{
	Super::BeginPlay();

	HomeLocation = GetActorLocation();

	if (APlayerController* Controller = UGameplayStatics::GetPlayerController(this, 0))
	{
		EnableInput(Controller);
		InputComponent->BindKey(EKeys::F, IE_Pressed, this, &ACarryBlock::HandleInteract);
	}
}

void ACarryBlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Carrier && GetActorLocation().Z < ResetHeight)
	{
		BlockMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
		SetActorLocation(HomeLocation, false, nullptr, ETeleportType::TeleportPhysics);
	}
}

bool ACarryBlock::IsCarried() const
{
	return Carrier != nullptr;
}

void ACarryBlock::HandleInteract()
{
	if (GFrameCounter == LastActionFrame)
	{
		return;
	}

	ACharacter* Player = Cast<ACharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Player)
	{
		return;
	}

	if (Carrier)
	{
		LastActionFrame = GFrameCounter;
		Drop();
		return;
	}

	if (!IsCarryingBlock(Player) && FVector::Dist(Player->GetActorLocation(), GetActorLocation()) <= PickupRange)
	{
		LastActionFrame = GFrameCounter;
		PickUp(Player);
	}
}

void ACarryBlock::PickUp(ACharacter* Character)
{
	Carrier = Character;
	BlockMesh->SetSimulatePhysics(false);
	BlockMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttachToComponent(Character->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	SetActorRelativeLocation(CarryOffset);
}

void ACarryBlock::Drop()
{
	const FVector DropLocation = Carrier->GetActorLocation() + Carrier->GetActorRotation().RotateVector(DropOffset);

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorLocationAndRotation(DropLocation, FRotator::ZeroRotator, false, nullptr, ETeleportType::TeleportPhysics);
	BlockMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	BlockMesh->SetSimulatePhysics(true);
	BlockMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	Carrier = nullptr;
}

bool ACarryBlock::IsCarryingBlock(const ACharacter* Character)
{
	TArray<AActor*> Attached;
	Character->GetAttachedActors(Attached);
	return Attached.ContainsByPredicate([](const AActor* Actor) { return Actor->IsA<ACarryBlock>(); });
}
