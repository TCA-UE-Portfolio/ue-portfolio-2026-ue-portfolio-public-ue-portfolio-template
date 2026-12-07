#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Activatable.generated.h"

UINTERFACE(MinimalAPI)
class UActivatable : public UInterface
{
	GENERATED_BODY()
};

/// <summary>
/// Implemented by actors that can be switched on and off by a trigger such as a timed switch.
/// </summary>
class FIRSTPERSON_API IActivatable
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Turns the actor behavior on or off.
	/// </summary>
	/// <param name="bNewActive">True to activate, false to deactivate.</param>
	virtual void SetActive(bool bNewActive) = 0;
};
