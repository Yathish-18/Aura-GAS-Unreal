// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Player/AuraPlayerState.h"


void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	UAuraAttributeSet* AS = CastChecked<UAuraAttributeSet>(AttributeSet);
	check(AttributeInfo);
	for (auto& Pair:AS->TagsToAttributes)
	{
		BroadcastAttributeInfo(Pair.Key, Pair.Value());
	}
		
}

void UAttributeMenuWidgetController::BindCallbacksToDependancies()
{
	UAuraAttributeSet* AS = CastChecked<UAuraAttributeSet>(AttributeSet);
	check(AttributeInfo);
	for (auto& Pair:AS->TagsToAttributes)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddLambda(
			[this, Pair](const FOnAttributeChangeData)
			{
				BroadcastAttributeInfo(Pair.Key, Pair.Value());
			}
			);
	}

	AAuraPlayerState* AuraPlayerState =  CastChecked<AAuraPlayerState>(PlayerState);
	AuraPlayerState->OnAttributeChangedDelegate.AddLambda(
	[this](int32 Points)
		{
			AttributesPointChangedDelegate.Broadcast(Points);
		}
	);
	
}

void UAttributeMenuWidgetController::BroadcastAttributeInfo(const FGameplayTag& AttributeTag,const FGameplayAttribute& Attribute) const
{
	FAuraAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(AttributeTag);
	Info.AttributeValue = Attribute.GetNumericValue(AttributeSet);
	AttributeInfoDelegate.Broadcast(Info);

	AAuraPlayerState* AuraPlayerState =  CastChecked<AAuraPlayerState>(PlayerState);
	AttributesPointChangedDelegate.Broadcast(AuraPlayerState->GetAttributePoints());
}
