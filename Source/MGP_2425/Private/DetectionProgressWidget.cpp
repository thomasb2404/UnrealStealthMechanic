// Fill out your copyright notice in the Description page of Project Settings.

#include "DetectionProgressWidget.h"

void UDetectionProgressWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UDetectionProgressWidget::SetBarValuePercent(float const value)
{
	DetectionProgress->SetPercent(value);

	if (value >= 0.75f)
	{
		//Set colour red
		DetectionProgress->SetFillColorAndOpacity(FLinearColor(255, 0, 0, 0.8));
	}
	else if (value >= 0.25f)
	{
		//Set colour orange
		DetectionProgress->SetFillColorAndOpacity(FLinearColor(255, 255, 0, 0.8));
	}
	else
	{
		//set colour green
		DetectionProgress->SetFillColorAndOpacity(FLinearColor(0, 255, 0, 0.8));
	}
}
