#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Activatable.h"
#include "MovingPlatform.generated.h"

class UStaticMeshComponent;

/// <summary>
/// A platform that travels between its spawn location (point A) and a configurable
/// offset (point B) at constant speed.
/// </summary>
UCLASS()
class FIRSTPERSON_API AMovingPlatform : public AActor, public IActivatable
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the mesh component and enables ticking.
	/// </summary>
	AMovingPlatform();

	/// <summary>
	/// Advances the platform toward its current target.
	/// </summary>
	/// <param name="DeltaTime">Seconds elapsed since the previous frame.</param>
	virtual void Tick(float DeltaTime) override;

	/// <summary>
	/// Enables or disables the platform movement.
	/// </summary>
	/// <param name="bNewActive">True to allow movement, false to stop or return to point A.</param>
	UFUNCTION(BlueprintCallable, Category = "Platform")
	virtual void SetActive(bool bNewActive) override;

protected:
	/// <summary>
	/// Caches the world locations of points A and B.
	/// </summary>
	virtual void BeginPlay() override;

private:
	/// <summary>
	/// Resolves the world location the platform is currently heading to.
	/// </summary>
	/// <returns>The target location in world space.</returns>
	FVector ResolveTarget() const;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<UStaticMeshComponent> PlatformMesh;

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (MakeEditWidget = true))
	FVector TargetOffset = FVector(0.0f, 0.0f, 300.0f);

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (ClampMin = "0.0"))
	float Speed = 200.0f;

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (ClampMin = "0.0"))
	float WaitTime = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Platform")
	bool bActive = true;

	UPROPERTY(EditAnywhere, Category = "Platform")
	bool bPingPong = true;

	FVector StartLocation = FVector::ZeroVector;
	FVector EndLocation = FVector::ZeroVector;
	float WaitRemaining = 0.0f;
	bool bMovingToEnd = true;
};