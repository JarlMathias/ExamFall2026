/** @file ResourceWidget.h
 * @brief UI panel for a resource point: shows its resource and lets the selected boat travel there. */
#pragma once
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "ResourceWidget.generated.h"

class UTextBlock;
class UButton;
class AC_PortBase;

/** @brief Widget shown when a resource point is clicked.
 * Displays the name, description and stored amount of the resource point's item, previews the
 * path from the selected boat to the point, and offers normal / storm-avoiding travel buttons. */
UCLASS()
class GAMETEST2D_API UResourceWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	/** @brief Binds buttons and the inventory-changed event, fills in the texts, sets every boat's
	 * CurrentPortForPath to this point and draws a path preview from the selected boat. */
	virtual void NativeConstruct() override;
	/** @brief Unbinds the inventory-changed event and removes the path overlay from the map. */
	virtual void NativeDestruct() override;
	
	/** @brief Updates the name, description and amount texts from the first item in the resource point's inventory. */
	UFUNCTION()
	void RefreshInventory();
	
	/** Resource point (port) this widget displays; set via SetResourcePoint() before the widget is constructed. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Point")
	TObjectPtr<AC_PortBase> ResourcePoint = nullptr;
	
	/** Sends the selected boat to the resource point using the regular map. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TravelButton;
	
	/** Sends the selected boat to the resource point using the storm-free map. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NotStormTravelButton;
	
	/** Closes the widget. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	/** Displays the resource's name. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextName;
	
	/** Displays the resource's description. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextDescription;
	
	/** Displays the amount currently stored at the resource point. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextAmount;
	
	/** @brief Removes the widget from its parent. */
	UFUNCTION()
	void OnCloseClicked();
	
public:
	/** @brief Sets the resource point this widget displays.
	 * @param InPort The resource point to display. */
	void SetResourcePoint(AC_PortBase* InPort);
	
	/** @brief Refreshes the displayed resource information. */
	void Refresh();
	
	/** @brief Commits the normal path preview and moves the selected boat to the resource point. */
	UFUNCTION(BlueprintCallable)
	void OnTravelClicked();
	
	/** @brief Moves the selected boat to the resource point along a storm-avoiding route. */
	UFUNCTION(BlueprintCallable)
	void OnNotStormTravelClicked();
};
