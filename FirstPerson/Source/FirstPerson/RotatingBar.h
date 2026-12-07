#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotatingBar.generated.h"

class URotatingMovementComponent;

/// <summary>
/// An actor that spins around its location at a constant rate. The shape is defined by Blueprint children:
/// add the meshes as children of the pivot there.
/// </summary>
UCLASS()
class FIRSTPERSON_API ARotatingBar : public AActor
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the pivot and the rotating movement component.
	/// </summary>
	ARotatingBar();

protected:
	/// <summary>
	/// Starts the rotation using the configured rate.
	/// </summary>
	virtual void BeginPlay() override;

	/// <summary>
	/// Point the actor rotates around.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bar")
	TObjectPtr<USceneComponent> Pivot;

	/// <summary>
	/// Drives the rotation of the whole actor.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bar")
	TObjectPtr<URotatingMovementComponent> RotatingMovement;

private:
	/// <summary>
	/// Rotation applied every second, in degrees. Negative values spin the opposite way.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Bar")
	FRotator RotationRate = FRotator(0.0f, 90.0f, 0.0f);
};
