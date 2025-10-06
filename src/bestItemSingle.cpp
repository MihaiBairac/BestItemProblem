#include "bestItemSingle.h"
#include <assert.h>

// Solution 1
BestItemFinder_VOne::BestItemFinder_VOne(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList)
{
	assert(itemList.size() == itemMasterDataList.size());

	// Initial Steps
	// NOTE! Each item iD in either list may not be consecutive or matching in both lists
	// We have to iterate both lists
	 
	// 1. Cache Item data for faster lookup
	// Complexity Cost: O(N * N * logN)
	for (const Item& item : itemList)
	{
		if (item.bricks.size() >= 2)
		{
			Item item_ = item;
			item_.sortBricksInIDAscendingOrder(); // O(N * logN)
			m_itemMap.emplace(item_.id, item_); // O(1)
		}
		else
		{ 
			m_itemMap.emplace(item.id, item); // O(1)
		}
	}

	// 2. Cache MasterData for faster lookup
	// Complexity Cost: O(N)
	for (const ItemMasterData& itemMasterData : itemMasterDataList)
	{
		m_itemToMasterDataMap.emplace(itemMasterData.id, itemMasterData.masterData); // O(1)
	}
}

ItemID BestItemFinder_VOne::GetBestItem(const BrickList& modelBrickList)
{
	// Query Steps:	

	// 1. Sort initial brick id list - to ensure the ids would match in case the order is not the same
	// Complexity Cost: O(N * logN)
	BrickList modelSortedBrickList = modelBrickList;
	if (modelSortedBrickList.size() >= 2)
	{
		std::sort(modelSortedBrickList.begin(), modelSortedBrickList.end()); // sort in ascending order
	}

	// 2. Identify the list of item candidates based on m_itemMap
	// Complexity Cost: O(N * N)
	ItemIDList itemIDCandidates;
	for (const auto& pair : m_itemMap) // downside -> looping through all the items!
	{
		const Item& item = pair.second;

		// brick count should match
		// NOTE! At this stage the item brick list is already sorted!
		if (item.bricks.size() == modelSortedBrickList.size())
		{
			auto result = std::mismatch(item.bricks.begin(), item.bricks.end(), modelSortedBrickList.begin(), Brick::brickComparetor); // O(N)
			// Checking vectors are equal or not
			if (result.first == item.bricks.end() && result.second == modelSortedBrickList.end()) // equal
			{
				itemIDCandidates.push_back(item.id); // O(1)
			}
		}
	}
	
	// NOTE! If no candidates are found - invalid item id is returned!

	// 3. Identify the best item based on the list of item candidates using the rules
	// Complexity Cost: O(N)
	ItemMasterData bestItemMasterData{ cInvalidItemId, { ItemStatus::None, 9999.99f } };
	for (const ItemID& itemID : itemIDCandidates)
	{
		auto foundIt = m_itemToMasterDataMap.find(itemID); // O(1)
		if (foundIt != m_itemToMasterDataMap.cend()) // found
		{
			const MasterData& masterData = foundIt->second;

			// 0 rule - skip Discontinued items
			if (masterData.status == ItemStatus::Discontinued)
				continue;

			// 1st rule - status has priority over price
			bool isCrrBestItem = false;
			if (masterData.status > bestItemMasterData.masterData.status) // if better or same status, update best item
			{
				isCrrBestItem = true;
			}
			// 2nd rule - if status check is passed, check price
			else if (masterData.status == bestItemMasterData.masterData.status) // if same status, check price
			{
				if (masterData.price <= bestItemMasterData.masterData.price) // if price is better or same, update best item
				{
					isCrrBestItem = true;
				}
			}
			if (isCrrBestItem)
			{
				bestItemMasterData.id = itemID;
				bestItemMasterData.masterData = masterData;
			}
		}
		else // not found - should never get here
		{
			return cInvalidItemId;
		}
	}

	return bestItemMasterData.id;
}

// ###########################################################################
// ###########################################################################

// Solution 2
BestItemFinder_VTwo::BestItemFinder_VTwo(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList)
{
	assert(itemList.size() == itemMasterDataList.size());

	// Initial Steps
	// NOTE! Each item iD in either list may not be consecutive or matching in both lists
	// We have to iterate both lists

	// 1. Cache Item data for faster lookup
	// Complexity Cost: O(N * N * logN)
	for (const Item& item : itemList)
	{
		// NOTE! Caching brick data in a sorted set we avoid sorting the initial Item brick list later on or now
		// Complexity Cost: O(N * logN)
		BrickSortedSet brickSortedSet;
		for (const Brick& brick : item.bricks)
		{
			brickSortedSet.emplace(brick); // O(logN)
		}

		ItemData itemData{ std::move(brickSortedSet), {}}; // master data populated at next step
		m_itemToItemDataMap[item.id] = std::move(itemData); // O(1)

		//NOTE! Idea - could even filter out Discountinued items here - NOT DONE

		m_brickCountToItemsMap[item.bricks.size()].emplace(item.id); // O(1)
	}

	// 2. Cache MasterData for faster lookup
	// Complexity Cost: O(N)
	for (const ItemMasterData& itemMasterData : itemMasterDataList)
	{
		auto itMDL = m_itemToItemDataMap.find(itemMasterData.id); // O(1)
		if (itMDL != m_itemToItemDataMap.end())
		{
			auto& itemDataTupleRef = itMDL->second;
			std::get<1>(itemDataTupleRef) = itemMasterData.masterData;
		}
	}
}

ItemID BestItemFinder_VTwo::GetBestItem(const BrickList& modelBrickList)
{
	// Query Steps:	
	
	// 1. populatd sorted set with model bricks  - to ensure the ids would match in case the order is not the same
	// Complexity Cost: O(N * logN)
	BrickSortedSet modelSortedBrickSet;
	for (const Brick& brick : modelBrickList)
	{
		modelSortedBrickSet.emplace(brick); // O(logN)
	}
	 
	// 2. Get the Item candidates based on the model brick list size
	auto foundIt = m_brickCountToItemsMap.find(modelBrickList.size()); // O(1)
	if (foundIt != m_brickCountToItemsMap.cend()) // found
	{
		const ItemIDSet& itemIDCandidates = foundIt->second;

		// 3. Identify the best candidate based on the brick -> item candidates + rules
		// Complexity Cost: O(N * N)
		ItemMasterData bestItemMasterData{ cInvalidItemId, { ItemStatus::None, 9999.99f } };
		for (const ItemID& itemID : itemIDCandidates)
		{
			auto foundIt = m_itemToItemDataMap.find(itemID); // O(1)
			if (foundIt != m_itemToItemDataMap.cend()) // found
			{
				const ItemData& itemDataTuple = foundIt->second;
				const MasterData& masterData = std::get<1>(itemDataTuple);

				// 0 rule - skip Discontinued items
				if (masterData.status == ItemStatus::Discontinued)
					continue;

				const BrickSortedSet& itemSortedBrickSet = std::get<0>(itemDataTuple);

				assert(itemSortedBrickSet.size() == modelSortedBrickSet.size());

				auto result = std::mismatch(itemSortedBrickSet.begin(), itemSortedBrickSet.end(), modelSortedBrickSet.begin(), Brick::brickComparetor); // O(N)
				// Checking vectors are equal or not
				if (result.first == itemSortedBrickSet.end() && result.second == modelSortedBrickSet.end()) // equal
				{
					// 1st rule - status has priority over price
					bool isCrrBestItem = false;
					if (masterData.status > bestItemMasterData.masterData.status) // if better or same status, update best item
					{
						isCrrBestItem = true;
					}
					// 2nd rule - if status check is passed, check price
					else if (masterData.status == bestItemMasterData.masterData.status) // if same status, check price
					{
						if (masterData.price <= bestItemMasterData.masterData.price) // if price is better or same, update best item
						{
							isCrrBestItem = true;
						}
					}
					if (isCrrBestItem)
					{
						bestItemMasterData.id = itemID;
						bestItemMasterData.masterData = masterData;
					}
				}
			}
			else // not found - should never reach this
			{
				return cInvalidItemId;
			}
		}

		return bestItemMasterData.id;
	}

	return cInvalidItemId;
}