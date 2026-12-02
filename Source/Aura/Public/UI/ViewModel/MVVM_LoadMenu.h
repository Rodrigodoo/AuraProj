

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "MVVM_LoadMenu.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSlotSelectedSignature);

class UMVVM_LoadSlot;
/**
 * Load Menu Base Model-View-ViewModel class
 */
UCLASS()
class AURA_API UMVVM_LoadMenu : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	// Class of MVVM to use when creating View Models
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMVVM_LoadSlot> LoadSlotViewModelClass;
	
	// Delegate to signal whenever a slot was selected
	UPROPERTY(BlueprintAssignable)
	FSlotSelectedSignature SlotSelectedDelegate;
	
	// Initializes the Load Slots View Models
	void InitializeLoadSlots();
	
	// Retrieves the Load Slot View Model by index
	UFUNCTION(BlueprintPure)
	UMVVM_LoadSlot* GetLoadSlotByIndex(const int Index) const;
	
	// Process whenever a New Slot Button is Pressed
	UFUNCTION(BlueprintCallable)
	void NewSlotButtonPressed(int32 SlotIndex, const FString& EnteredName);
	
	// Process whenever a New Game Button is Pressed
	UFUNCTION(BlueprintCallable)
	void NewGameButtonPressed(const int32 SlotIndex);
	
	// Process whenever a Select Slot Button is Pressed
	UFUNCTION(BlueprintCallable)
	void SelectSlotButtonPressed(const int32 SlotIndex);
	
	// Process whenever the Play Button is Pressed
	UFUNCTION(BlueprintCallable)
	void PlayButtonPressed();
	
	// Process whenever the Delete Button is Pressed
	UFUNCTION(BlueprintCallable)
	void DeleteButtonPressed();
	
	// Populate the data in the load slot
	void LoadData();
private:
	// Map to track all the existing Model Views for the Load Slots
	UPROPERTY()
	TMap<int32, UMVVM_LoadSlot*> LoadSlots;
	
	// Pointer for the 0 Load Slot
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_0;
	// Pointer for the 1 Load Slot
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_1;
	// Pointer for the 2 Load Slot
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_2;
	
	// The Currently Selected Slot
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> SelectedLoadSlot;
};
