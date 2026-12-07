#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimedSwitch.generated.h"

class UBoxComponent;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimedSwitchChanged, bool, bIsActive);

/// <summary>
/// A floor switch that activates its targets for a limited time when a character steps on its trigger.
/// Stepping on it again while active restarts the countdown. The shape is defined by Blueprint children:
/// add meshes and resize the trigger there. Every static mesh of the actor is tinted red when inactive and green when active.
/// </summary>
UCLASS()
class FIRSTPERSON_API ATimedSwitch : public AActor
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Creates the root and the trigger volume.
	/// </summary>
	ATimedSwitch();

	/// <summary>
	/// Advances the countdown and deactivates the targets when it reaches zero.
	/// </summary>
	/// <param name="DeltaTime">Seconds elapsed since the previous frame.</param>
	virtual void Tick(float DeltaTime) override;

	/// <summary>
	/// Activates the targets and starts or restarts the countdown.
	/// </summary>
	UFUNCTION(BlueprintCallable, Category = "Switch")
	void Activate();

	/// <summary>
	/// Reports whether the targets are currently active.
	/// </summary>
	/// <returns>True while the countdown is running.</returns>
	UFUNCTION(BlueprintPure, Category = "Switch")
	bool IsActive() const;

	/// <summary>
	/// Gets the seconds left before the targets are deactivated.
	/// </summary>
	/// <returns>The remaining time, or zero when inactive.</returns>
	UFUNCTION(BlueprintPure, Category = "Switch")
	float GetRemainingTime() const;

	/// <summary>
	/// Gets the remaining time as a fraction of the duration, useful to drive a countdown indicator in a Blueprint child.
	/// </summary>
	/// <returns>A value from 0 to 1.</returns>
	UFUNCTION(BlueprintPure, Category = "Switch")
	float GetRemainingFraction() const;

	/// <summary>
	/// Broadcast whenever the switch turns on or off.
	/// </summary>
	UPROPERTY(BlueprintAssignable, Category = "Switch")
	FOnTimedSwitchChanged OnStateChanged;

protected:
	/// <summary>
	/// Binds the trigger overlap, prepares the tinted materials and shows the inactive color.
	/// </summary>
	virtual void BeginPlay() override;

	/// <summary>
	/// Called whenever the tint changes so a Blueprint child can react, for example to color lights.
	/// </summary>
	/// <param name="NewColor">The color now shown by the switch.</param>
	UFUNCTION(BlueprintImplementableEvent, Category = "Switch")
	void OnColorChanged(FLinearColor NewColor);

	/// <summary>
	/// Volume that detects characters stepping on the switch. Resize it in the Blueprint child.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
	TObjectPtr<UBoxComponent> Trigger;

private:
	/// <summary>
	/// Starts the activation when a character enters the trigger.
	/// </summary>
	UFUNCTION()
	void HandleTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/// <summary>
	/// Turns the targets off and shows the inactive color.
	/// </summary>
	void Deactivate();

	/// <summary>
	/// Forwards the state to every target that implements the activatable interface.
	/// </summary>
	/// <param name="bNewActive">The state to apply.</param>
	void SetTargetsActive(bool bNewActive);

	/// <summary>
	/// Tints every mesh of the actor and notifies the Blueprint event.
	/// </summary>
	/// <param name="Color">The color to show.</param>
	void ApplyColor(const FLinearColor& Color);

	/// <summary>
	/// Actors implementing the activatable interface that this switch controls.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Switch")
	TArray<TObjectPtr<AActor>> Targets;

	/// <summary>
	/// Seconds the targets stay active after each activation.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Switch", meta = (ClampMin = "0.1"))
	float Duration = 8.0f;

	/// <summary>
	/// Color shown while the switch is off.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Switch|Color")
	FLinearColor InactiveColor = FLinearColor::Red;

	/// <summary>
	/// Color shown while the switch is on.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Switch|Color")
	FLinearColor ActiveColor = FLinearColor::Green;

	/// <summary>
	/// Name of the vector parameter the mesh materials expose for the tint.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Switch|Color")
	FName ColorParameterName = TEXT("Color");

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> TintedMaterials;

	float RemainingTime = 0.0f;
};
