

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AuraGameInstance.generated.h"

class UAuraLoadMenuSaveGame;
class USaveGame;
class UMVVM_LoadSlot;
class UAuraAbilityInfoDataAsset;
class UAuraCharacterClassInfoDataAsset;
/**
 * Game Instance for Aura Project.
 * Stores any data for the game as a whole
 */
UCLASS()
class AURA_API UAuraGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	// Data Asset that stores all the information relating to Enemies' RPG Class
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults")
	TObjectPtr<UAuraCharacterClassInfoDataAsset> CharacterClassInfoDataAsset;
	
	// Data Asset that stores all the information relating to Abilities
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults")
	TObjectPtr<UAuraAbilityInfoDataAsset> AbilityInfoDataAsset;
	
	// Save Game Class for the Load Menu
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<USaveGame> LoadMenuSaveGameClass;

	// Saves the Load Slot Data to Disk
	void SaveSlotData(UMVVM_LoadSlot* LoadSlot);
	
	// Deletes the Load Slot
	static void DeleteSlot(const FString& LoadSlotName);
	
	// Retrieves the Saved Slot Data for a Specific Slot
	// Returns nullptr if no Save Slot exists
	UAuraLoadMenuSaveGame* GetSavedSlotData(const FString& SlotName);
	
};
