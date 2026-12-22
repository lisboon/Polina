// Copyright 2026, Polina. All Rights Reserved.

#include "Interaction/PoliInteractionPromptWidget.h"
#include "Interaction/PoliInteractable.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UPoliInteractionPromptWidget::SetTarget(AActor* NewTarget)
{
	Target = NewTarget;

	if (!Target)
	{
		PromptRoot->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UPoliInteractionPromptWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PromptRoot->SetVisibility(ESlateVisibility::Collapsed);
}

void UPoliInteractionPromptWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!IsValid(Target))
	{
		return;
	}

	FVector2D ScreenPosition;
	const bool bIsOnScreen = UGameplayStatics::ProjectWorldToScreen(GetOwningPlayer(), Target->GetActorLocation() + WorldOffset, ScreenPosition);
	const ESlateVisibility NewVisibility = bIsOnScreen ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed;

	if (PromptRoot->GetVisibility() != NewVisibility)
	{
		PromptRoot->SetVisibility(NewVisibility);
	}

	if (!bIsOnScreen)
	{
		return;
	}

	ScreenPosition /= UWidgetLayoutLibrary::GetViewportScale(this);

	const FVector2D PromptSize = PromptRoot->GetDesiredSize();
	PromptRoot->SetRenderTranslation(ScreenPosition - FVector2D(PromptSize.X * 0.5f, PromptSize.Y));

	const IPoliInteractable* Interactable = Cast<IPoliInteractable>(Target);
	ActionText->SetText(Interactable->GetInteractionText(GetOwningPlayerPawn()));
}
