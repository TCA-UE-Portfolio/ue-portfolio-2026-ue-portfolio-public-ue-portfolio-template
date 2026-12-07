#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Activatable.h"
#include "ActivationRelay.generated.h"

/// <summary>
/// An invisible actor that forwards activation to its targets while at least one source is active.
/// Lets several switches control the same target without cancelling each other.
/// </summary>
UCLASS()
class FIRSTPERSON_API AActivationRelay : public AActor, public IActivatable
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the root component.
	/// </summary>
	AActivationRelay();

	/// <summary>
	/// Counts an activation source on or off and updates the targets.
	/// </summary>
	/// <param name="bNewActive">True when a source turns on, false when it turns off.</param>
	virtual void SetActive(bool bNewActive) override;

private:
	/// <summary>
	/// Actors implementing the activatable interface that follow this relay.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Relay")
	TArray<TObjectPtr<AActor>> Targets;

	int32 ActiveSources = 0;
};
