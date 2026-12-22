// Copyright 2026, Polina. All Rights Reserved.

#include "Player/PoliPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Interaction/PoliInteractionComponent.h"
#include "Interaction/PoliInteractionPromptWidget.h"

void APoliPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!IsLocalPlayerController())
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	Subsystem->AddMappingContext(DefaultMappingContext, 0);
}

void APoliPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!IsLocalPlayerController())
	{
		return;
	}

	if (!InteractionPromptWidget && ensureMsgf(InteractionPromptWidgetClass, TEXT("InteractionPromptWidgetClass is not set in %s."), *GetNameSafe(this)))
	{
		InteractionPromptWidget = CreateWidget<UPoliInteractionPromptWidget>(this, InteractionPromptWidgetClass);
		InteractionPromptWidget->AddToViewport();
	}

	UPoliInteractionComponent* InteractionComponent = InPawn->FindComponentByClass<UPoliInteractionComponent>();

	if (InteractionComponent && InteractionPromptWidget)
	{
		InteractionComponent->OnFocusChanged.AddDynamic(InteractionPromptWidget.Get(), &UPoliInteractionPromptWidget::SetTarget);
	}
}

void APoliPlayerController::OnUnPossess()
{
	APawn* UnpossessedPawn = GetPawn();
	UPoliInteractionComponent* InteractionComponent = UnpossessedPawn ? UnpossessedPawn->FindComponentByClass<UPoliInteractionComponent>() : nullptr;

	if (InteractionComponent && InteractionPromptWidget)
	{
		InteractionComponent->OnFocusChanged.RemoveDynamic(InteractionPromptWidget.Get(), &UPoliInteractionPromptWidget::SetTarget);
		InteractionPromptWidget->SetTarget(nullptr);
	}

	Super::OnUnPossess();
}
