


#include "UI/ViewModel/MVVM_LoadMenu.h"

#include "Game/AuraGameInstance.h"
#include "Game/AuraLoadMenuSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ViewModel/MVVM_LoadSlot.h"

void UMVVM_LoadMenu::InitializeLoadSlots()
{
	// Create the Load Slot View Models
	LoadSlot_0 = NewObject<UMVVM_LoadSlot>(this, LoadSlotViewModelClass);
	LoadSlot_1 = NewObject<UMVVM_LoadSlot>(this, LoadSlotViewModelClass);
	LoadSlot_2 = NewObject<UMVVM_LoadSlot>(this, LoadSlotViewModelClass);
	
	// Initialize Slot Names
	LoadSlot_0->LoadSlotName = FString("LoadSlot_0");
	LoadSlot_1->LoadSlotName = FString("LoadSlot_1");
	LoadSlot_2->LoadSlotName = FString("LoadSlot_2");
	
	// Add the Load Slot View Models to the Map
	LoadSlots.Add(0,LoadSlot_0);
	LoadSlots.Add(1,LoadSlot_1);
	LoadSlots.Add(2,LoadSlot_2);
}

UMVVM_LoadSlot* UMVVM_LoadMenu::GetLoadSlotByIndex(const int Index) const
{
	return LoadSlots.FindChecked(Index);
}

void UMVVM_LoadMenu::NewSlotButtonPressed(int32 SlotIndex, const FString& EnteredName)
{
	 UAuraGameInstance* AuraGameInstance = Cast<UAuraGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	 if (!AuraGameInstance)
	 {
	 	// Early Check
		return; 
	 }
	
	// Set the relevant data to the Load Slot
	UMVVM_LoadSlot* LoadSlot = LoadSlots.FindChecked(SlotIndex);
	LoadSlot->SetPlayerName(EnteredName);
	LoadSlot->SetMapName(AuraGameInstance->DefaultMapName);
	LoadSlot->SetLoadSlotStatus(Taken);
	
	// Save the Data to Disk
	AuraGameInstance->SaveSlotData(LoadSlot);
}

void UMVVM_LoadMenu::NewGameButtonPressed(const int32 SlotIndex)
{
	// Broadcast to change to the next widget
	LoadSlots.FindChecked(SlotIndex)->SetLoadSlotStatus(EnterName);
}

void UMVVM_LoadMenu::SelectSlotButtonPressed(const int32 SlotIndex)
{
	// Broadcast that a slot was selected
	SlotSelectedDelegate.Broadcast();
	
	// Cache the Selected Slot
	SelectedLoadSlot = LoadSlots.FindChecked(SlotIndex);
	
	// Broadcast to Slots which should be enabled
	for (const auto& Slot : LoadSlots)
	{
		// Disable the selected button and enable all others
		Slot.Value->EnableSelectSlotButtonDelegate.Broadcast(Slot.Key != SlotIndex);
	}
}

void UMVVM_LoadMenu::PlayButtonPressed()
{
	// Early Exits
	UAuraGameInstance* AuraGameInstance = Cast<UAuraGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (!AuraGameInstance)
	{
		return;
	}
	if (!IsValid(SelectedLoadSlot))
	{
		return;
	}
	
	// Travel to the map specified on the Load Slot
	AuraGameInstance->TravelToMap(SelectedLoadSlot);
}

void UMVVM_LoadMenu::DeleteButtonPressed()
{
	// Early Exit
	if (!IsValid(SelectedLoadSlot))
	{
		return;
	}
	
	// Delete the Load Slot (If it exists) and set it to vacant and enabled
	UAuraGameInstance::DeleteSlot(SelectedLoadSlot->LoadSlotName);
	SelectedLoadSlot->SetLoadSlotStatus(Vacant);
	SelectedLoadSlot->EnableSelectSlotButtonDelegate.Broadcast(true);
}

void UMVVM_LoadMenu::LoadData()
{
	UAuraGameInstance* AuraGameInstance = Cast<UAuraGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (!AuraGameInstance)
	{
		// Early Check
		return; 
	}
	
	// Loop through all the Load Slot and fill its data
	for (const auto& Slot : LoadSlots)
	{
		if (UAuraLoadMenuSaveGame* SaveObject = AuraGameInstance->GetSavedSlotData(Slot.Value->LoadSlotName))
		{
			// Get its Player Name and set its status to taken
			Slot.Value->SetPlayerName(SaveObject->PlayerName);
			Slot.Value->SetMapName(SaveObject->MapName);
			Slot.Value->SetLoadSlotStatus(Taken);
		}
	}
}
