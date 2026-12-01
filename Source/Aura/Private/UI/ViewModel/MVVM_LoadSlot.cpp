


#include "UI/ViewModel/MVVM_LoadSlot.h"

void UMVVM_LoadSlot::SetLoadSlotStatus(const ESlotStatus NewSlotStatus)
{
	SetWidgetSwitcherIndexDelegate.Broadcast(NewSlotStatus);
}

void UMVVM_LoadSlot::SetPlayerName(const FString& InPlayerName)
{
	UE_MVVM_SET_PROPERTY_VALUE(PlayerName, InPlayerName);
}

void UMVVM_LoadSlot::SetMapName(const FString& InMapName)
{
	UE_MVVM_SET_PROPERTY_VALUE(MapName, InMapName);
}
