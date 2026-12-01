

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "MVVM_LoadSlot.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSetWidgetSwitcherIndexSignature, int32, WidgetSwitcherIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEnableSelectSlotButtonSignature, bool, bEnable);

/*
 * Slot Status Enum
 */
UENUM(BlueprintType)
enum ESlotStatus
{
	Vacant,
	EnterName,
	Taken
};

/**
 * Load Slot Base Model-View-ViewModel class
 */
UCLASS()
class AURA_API UMVVM_LoadSlot : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	// Changes the Slot Status
	void SetLoadSlotStatus(ESlotStatus NewSlotStatus);

	// The Slot Name for this Slot
	UPROPERTY()
	FString LoadSlotName;
	
	// The Load Slot Index for this Slot
	UPROPERTY()
	int32 LoadSlotIndex;
	
	// The status of this slot
	UPROPERTY()
	TEnumAsByte<ESlotStatus> SlotStatus;
	
	// Delegate to set Widget Switcher Index 
	UPROPERTY(BlueprintAssignable)
	FSetWidgetSwitcherIndexSignature SetWidgetSwitcherIndexDelegate;
	
	// Delegate to enable select slot button
	UPROPERTY(BlueprintAssignable)
	FEnableSelectSlotButtonSignature EnableSelectSlotButtonDelegate;
	
	//~ Begin - Field Notifies
	// The Player Name for this Slot
	UPROPERTY(EditAnywhere, BlueprintReadWrite, FieldNotify, Setter, Getter)
	FString PlayerName;
	
	// player Name Setter and Getter
	void SetPlayerName(const FString& InPlayerName);
	FString GetPlayerName() const { return PlayerName; };
	//~ End - Field Notifies
};
