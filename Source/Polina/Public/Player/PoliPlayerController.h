// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PoliPlayerController.generated.h"

class UInputMappingContext;
class UPoliInteractionPromptWidget;

UCLASS()
class POLINA_API APoliPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UPoliInteractionPromptWidget> InteractionPromptWidgetClass;

	UPROPERTY(Transient)
	TObjectPtr<UPoliInteractionPromptWidget> InteractionPromptWidget;

	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* InPawn) override;

	virtual void OnUnPossess() override;

};
