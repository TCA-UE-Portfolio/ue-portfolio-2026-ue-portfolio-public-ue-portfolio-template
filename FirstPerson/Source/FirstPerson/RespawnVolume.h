#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RespawnVolume.generated.h"

class UBoxComponent;

/// <summary>
/// A volume that moves any character entering it to a respawn point. Place it under pits to recover from falls.
/// </summary>
UCLASS()
class FIRSTPERSON_API ARespawnVolume : public AActor
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the trigger box.
	/// </summary>
	ARespawnVolume();

protected:
	/// <summary>
	/// Binds the trigger overlap.
	/// </summary>
	virtual void BeginPlay() override;

private:
	/// <summary>
	/// Teleports the overlapping character to the respawn point and stops its movement.
	/// </summary>
	UFUNCTION()
	void HandleTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/// <summary>
	/// Volume that detects falling characters.
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Respawn")
	TObjectPtr<UBoxComponent> Trigger;

	/// <summary>
	/// Actor whose transform characters are moved to.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Respawn")
	TObjectPtr<AActor> RespawnPoint;
};
