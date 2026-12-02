


#include "Game/AuraGameInstance.h"

#include "Game/AuraLoadMenuSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ViewModel/MVVM_LoadSlot.h"



void UAuraGameInstance::SaveSlotData(UMVVM_LoadSlot* LoadSlot)
{
	// Early check
	if (!LoadSlot)
	{
		return;
	}
	
	// Delete the Load Slot if it exists
	DeleteSlot(LoadSlot->LoadSlotName);
	
	USaveGame* SavedGameObject = UGameplayStatics::CreateSaveGameObject(LoadMenuSaveGameClass);
	UAuraLoadMenuSaveGame* LoadMenuSaveGame = Cast<UAuraLoadMenuSaveGame>(SavedGameObject);
	if (!LoadMenuSaveGame)
	{
		// Early check
		return;
	}
	
	// Record the relevant data
	LoadMenuSaveGame->PlayerName = LoadSlot->GetPlayerName();
	LoadMenuSaveGame->MapName = LoadSlot->GetMapName();
	
	// Save the Load Menu Save Object
	UGameplayStatics::SaveGameToSlot(LoadMenuSaveGame, LoadSlot->LoadSlotName, 0);
}

void UAuraGameInstance::DeleteSlot(const FString& LoadSlotName)
{
	// Note: User index should be something like a Steam ID
	// Therefore we are always checking the save objects by name
	if (UGameplayStatics::DoesSaveGameExist(LoadSlotName, 0))
	{
		UGameplayStatics::DeleteGameInSlot(LoadSlotName, 0);
	}
}

UAuraLoadMenuSaveGame* UAuraGameInstance::GetSavedSlotData(const FString& SlotName)
{
	// If the Saved slot already exists then return it
	// Note: User index should be something like a Steam ID
	// Therefore we are always checking the save objects by name
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		return Cast<UAuraLoadMenuSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
	}
	
	// Otherwise, return a nullptr
	return nullptr;
}

void UAuraGameInstance::TravelToMap(UMVVM_LoadSlot* LoadSlot)
{
	// Acquire information for later
	const FString SlotName = LoadSlot->LoadSlotName;

	// Travel to the Map
	UGameplayStatics::OpenLevelBySoftObjectPtr(LoadSlot, Maps.FindChecked(LoadSlot->GetMapName()));
}

void UAuraGameInstance::Init()
{
	Super::Init();
	
	// Add the Default Map
	Maps.Add(DefaultMapName, DefaultMap);
}
