// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PoliCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class POLINA_API APoliCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	APoliCharacter();

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> CameraComponent;

public:

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
