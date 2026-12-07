#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CarryBlock.generated.h"

class ACharacter;
class UStaticMeshComponent;

/// <summary>
/// A physics block the player can carry. Press F near it to pick it up and press F again to drop it in front of the player.
/// While dropped it simulates physics, so pressure switches detect it.
/// </summary>
UCLASS()
class FIRSTPERSON_API ACarryBlock : public AActor
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the physics mesh.
	/// </summary>
	ACarryBlock();

	/// <summary>
	/// Returns the block to its start location when it falls out of the level.
	/// </summary>
	/// <param name="DeltaTime">Seconds elapsed since the previous frame.</param>
	virtual void Tick(float DeltaTime) override;

	/// <summary>
	/// Reports whether a character is carrying this block.
	/// </summary>
	/// <returns>True while the block is attached to a character.</returns>
	UFUNCTION(BlueprintPure, Category = "Carry")
	bool IsCarried() const;

protected:
	/// <summary>
	/// Stores the home location and binds the interaction key.
	/// </summary>
	virtual void BeginPlay() override;

private:
	/// <summary>
	/// Drops the block if it is carried, otherwise picks it up when the player is in range and has free hands.
	/// </summary>
	void HandleInteract();

	/// <summary>
	/// Attaches the block to the character and disables its physics.
	/// </summary>
	/// <param name="Character">The character that picks the block up.</param>
	void PickUp(ACharacter* Character);

	/// <summary>
	/// Detaches the block and releases it in front of the character with physics enabled.
	/// </summary>
	void Drop();

	/// <summary>
	/// Checks whether a character already carries a block.
	/// </summary>
	/// <param name="Character">The character to inspect.</param>
	/// <returns>True when a block is attached to the character.</returns>
	static bool IsCarryingBlock(const ACharacter* Character);

	/// <summary>
	/// Block mesh that simulates physics when not carried.
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Carry")
	TObjectPtr<UStaticMeshComponent> BlockMesh;

	/// <summary>
	/// Maximum distance in centimeters from which the player can pick the block up.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Carry", meta = (ClampMin = "50.0"))
	float PickupRange = 250.0f;

	/// <summary>
	/// Location of the carried block relative to the character.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Carry")
	FVector CarryOffset = FVector(100.0f, 0.0f, 0.0f);

	/// <summary>
	/// Location in front of the character where the block is released.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Carry")
	FVector DropOffset = FVector(150.0f, 0.0f, 60.0f);

	/// <summary>
	/// Height below which a loose block returns to its start location.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Carry")
	float ResetHeight = -1000.0f;

	FVector HomeLocation = FVector::ZeroVector;

	UPROPERTY()
	TObjectPtr<ACharacter> Carrier;

	static uint64 LastActionFrame;
};
