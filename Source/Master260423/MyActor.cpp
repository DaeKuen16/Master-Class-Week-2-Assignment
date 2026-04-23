#include "MyActor.h"

AMyActor::AMyActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	// 아이템 데이터 생성
	FItemData PotionData;
	PotionData.ItemID = FName(TEXT("Potion"));
	PotionData.ItemName = TEXT("Heal Potion");
	PotionData.Description = TEXT("Heal");
	PotionData.RequiredTitle = FName(TEXT("Beginner"));

	FItemData SwordData;
	SwordData.ItemID = FName(TEXT("Sword"));
	SwordData.ItemName = TEXT("Nub Sword");
	SwordData.Description = TEXT("This is a sword that can only be used by beginners.");
	SwordData.RequiredTitle = FName(TEXT("Warrior"));

	ItemDataMap.Add(PotionData.ItemID, PotionData);
	ItemDataMap.Add(SwordData.ItemID, SwordData);

	// 칭호 획득
	AddTitle(FName(TEXT("Beginner")));

	// 아이템 추가
	AddItem(FName(TEXT("Potion")), 3);
	AddItem(FName(TEXT("Sword")), 1);

	PrintInventory();

	UseItem(0);
	UseItem(1);
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyActor::AddItem(FName ItemID, int32 Count)
{
	for (FInventoryItem& Item : Inventory)
	{
		if (Item.ItemID == ItemID)
		{
			Item.Count += Count;

			const FString ItemIDStr = ItemID.ToString();
			UE_LOG(LogTemp, Warning, TEXT("%s Increased number of items : Current %d"), *ItemIDStr, Item.Count);
			return;
		}
	}

	FInventoryItem NewItem;
	NewItem.ItemID = ItemID;
	NewItem.Count = Count;

	Inventory.Add(NewItem);

	const FString ItemIDStr = ItemID.ToString();
	UE_LOG(LogTemp, Warning, TEXT("%s Item added to Inventory : %d"), *ItemIDStr, Count);
}

void AMyActor::AddTitle(FName TitleName)
{
	OwnedTitles.Add(TitleName);

	const FString TitleStr = TitleName.ToString();
	UE_LOG(LogTemp, Warning, TEXT("Earn Title : %s"), *TitleStr);
}

bool AMyActor::CanUseItem(FName ItemID) const
{
	const FItemData* FoundItemData = ItemDataMap.Find(ItemID);

	if (FoundItemData == nullptr)
	{
		const FString ItemIDStr = ItemID.ToString();
		UE_LOG(LogTemp, Warning, TEXT("There is no item data : %s"), *ItemIDStr);
		return false;
	}

	if (FoundItemData->RequiredTitle.IsNone())
	{
		return true;
	}

	return OwnedTitles.Contains(FoundItemData->RequiredTitle);
}

void AMyActor::UseItem(int32 InventoryIndex)
{
	if (!Inventory.IsValidIndex(InventoryIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid inventory index."));
		return;
	}

	FInventoryItem& SelectedItem = Inventory[InventoryIndex];

	FItemData* FoundItemData = ItemDataMap.Find(SelectedItem.ItemID);
	if (FoundItemData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("There is no data for that item."));
		return;
	}

	if (!CanUseItem(SelectedItem.ItemID))
	{
		const FString RequiredTitleStr = FoundItemData->RequiredTitle.ToString();
		UE_LOG(LogTemp, Warning, TEXT("%s You cannot use the item because you do not have a title."), *RequiredTitleStr);
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("%s Successful use of item!"), *FoundItemData->ItemName);

	SelectedItem.Count--;

	if (SelectedItem.Count <= 0)
	{
		const FString RemovedItemName = FoundItemData->ItemName;
		Inventory.RemoveAt(InventoryIndex);
		UE_LOG(LogTemp, Warning, TEXT("%s The item has been removed from the inventory."), *RemovedItemName);
	}
}

void AMyActor::PrintInventory() const
{
	UE_LOG(LogTemp, Warning, TEXT("===== Current Inventory ====="));

	for (const FInventoryItem& Item : Inventory)
	{
		const FItemData* FoundItemData = ItemDataMap.Find(Item.ItemID);

		if (FoundItemData != nullptr)
		{
			const FString RequiredTitleStr = FoundItemData->RequiredTitle.ToString();

			UE_LOG(LogTemp, Warning, TEXT("Item Name : %s / Count : %d / Title Required : %s"),
				*FoundItemData->ItemName,
				Item.Count,
				*RequiredTitleStr);
		}
		else
		{
			const FString ItemIDStr = Item.ItemID.ToString();

			UE_LOG(LogTemp, Warning, TEXT("Unknown Item / ID: %s / Count : %d"),
				*ItemIDStr,
				Item.Count);
		}
	}
}