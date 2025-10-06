#include "bestItemMultiple.h"
#include <functional>
#include <assert.h>

BestItemFinder_MultipleItems::BestItemFinder_MultipleItems(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList)
{
	assert(itemList.size() == itemMasterDataList.size());

	// Initial Steps
	// NOTE! Each item iD in either list may not be consecutive or matching in both lists
	// We have to iterate both lists

	// 1. Cache Item data for faster lookup
	// Complexity Cost: O(N), N - item count
	for (const Item& item : itemList)
	{
		ItemData itemData{ item.bricks, {} }; // master data populated at next step
		m_itemToItemDataMap[item.id] = std::move(itemData); // O(1)
	}

	// 2. Cache MasterData for faster lookup
	// Complexity Cost: O(N), N - item count
	for (const ItemMasterData& itemMasterData : itemMasterDataList)
	{
		auto idmIt = m_itemToItemDataMap.find(itemMasterData.id); // O(1)
		if (idmIt != m_itemToItemDataMap.end())
		{
			auto& itemDataRef = idmIt->second;
			itemDataRef.second = itemMasterData.masterData;
		}
	}

	// 3. Cache Brick -> Best item for all items according to rules
	// Complexity Cost: O(N * B * K), N - item count, B - brick count, K - colour count
	for (const auto& pair : m_itemToItemDataMap) // O(N)
	{
		ItemID itemID = pair.first;
		const ItemData& itemData = pair.second;
		const MasterData& itemMasterData = itemData.second;

		// 0 rule - skip Discontinued items
		if (itemMasterData.status == ItemStatus::Discontinued)
			continue;

		// helper lambda to check best item
		auto checkIfBestItem = [](const MasterData& crrItemMasterData, const MasterData& bestItemMasterData) // O(1)
			{
				bool result = false;

				// 1st rule - status has priority over price
				if (crrItemMasterData.status > bestItemMasterData.status) // if better or same status, update best item
				{
					result = true;
				}
				// 2nd rule - if status check is passed, check price
				else if (crrItemMasterData.status == bestItemMasterData.status) // if same status, check price
				{
					if (crrItemMasterData.price <= bestItemMasterData.price) // if price is better or same, update best item
					{
						result = true;
					}
				}
				return result;
			};

		// Complexity Cost: O(B * K), B - brick count, K - colour count
		const BrickList& itemBrickList = itemData.first;
		for (const Brick& brick : itemBrickList) // O(B)
		{
			// skip bircks with invalid ids
			if (brick.id == cInvalidId)
				continue;

			BrickKey brickKey{ brick.id, brick.colourCodes }; // O(K)
			auto bestItemIt = m_brickKeyToBestItemPairMap.find(brickKey); // O(1)
			if (bestItemIt != m_brickKeyToBestItemPairMap.end()) // found
			{
				BestItemDataPair& currentBestItemPairRef = bestItemIt->second;

				if (checkIfBestItem(itemMasterData, currentBestItemPairRef.first.masterData)) // update 1st best item
				{
					// update 1st best item
					currentBestItemPairRef.first.id = itemID;
					currentBestItemPairRef.first.masterData = itemMasterData;
				}

				if (itemBrickList.size() == 1) // if item with only 1 brick
				{
					if (checkIfBestItem(itemMasterData, currentBestItemPairRef.second.masterData)) // update 2nd best item
					{
						// update 1st best item
						currentBestItemPairRef.second.id = itemID;
						currentBestItemPairRef.second.masterData = itemMasterData;
					}
				}

				// NOTE! Improvement idea:
				// Cache a list of up to 3 best items: 1st best, 2nd best and 3rd best
				// this way the result would be more flexible covering more cases !
				
			}
			else // not found
			{
				ItemMasterData itemData{ itemID, itemMasterData };
				BestItemDataPair bestItemPair{ itemData, { cInvalidId, {}} };

				if (itemBrickList.size() == 1) // if item with only 1 brick
				{
					bestItemPair.second = itemData;
				}
				m_brickKeyToBestItemPairMap.emplace(brickKey, std::move(bestItemPair)); // O(1)
			}
		}
	}
}

void BestItemFinder_MultipleItems::GetBestMultipleItems(const BrickList& modelBrickList, ItemIDList& resultOut)
{
	// check model brick list size
	if (modelBrickList.empty())
	{
		resultOut.push_back(cInvalidId);
		return;
	}

	// Query steps:

	// 1. Optimization  - Corner case for models with 1 brick
	// Complexity Cost: O(K), K - colout count
	if (modelBrickList.size() == 1)
	{
		BrickKey brickKey{ modelBrickList[0].id, modelBrickList[0].colourCodes}; // O(K)

		// skip bricks with invalid ids
		if (modelBrickList[0].id == cInvalidId)
		{
			resultOut.push_back(cInvalidId);
			return;
		}

		auto bestItemIt = m_brickKeyToBestItemPairMap.find(brickKey); // O(1)
		if (bestItemIt != m_brickKeyToBestItemPairMap.end()) // found
		{
			const BestItemDataPair& currentBestItemPairRef = bestItemIt->second;
			const ItemID& bestItemID = currentBestItemPairRef.second.id;

			if (bestItemID != cInvalidId) // if valid 
			{
				// priority has 2nd best item as has only 1 brick -> 1 to 1 match
				auto idmIt = m_itemToItemDataMap.find(bestItemID); // O(1)
				if (idmIt != m_itemToItemDataMap.end()) // found
				{
					const ItemData& itemData = idmIt->second;
					const BrickList& itemBrickList = itemData.first;
					if (itemBrickList.size() == 1 && itemBrickList[0] == modelBrickList[0]) // bricks match
					{
						resultOut.push_back(bestItemID); // O(1)
						return;
					}
				}
			}
		
			// 2nd best in this case would be the 1st best item in pair
			// Question - Should we cover 1 birck models with items with 2 bricks and more ???
			//const ItemID& secondBestItemID = currentBestItemPairRef.first.id;
			//resultOut.push_back(secondBestItemID);
			//return;

			// if we reach this point - no valid best item has been found
			resultOut.push_back(cInvalidId); // O(1)
			return;
		}
	}

	// For all cases where modelBrickList.size() >= 2

	// 2. Select best items based on each model brick input
	// Complexity Cost: O(B * logN), B - brick count, N - item count
	ItemIDSet uniqueBestItemIDs;
	for (const Brick& brick : modelBrickList)
	{
		// skip bricks with invalid ids
		if (brick.id == cInvalidId)
			continue;

		BrickKey brickKey{ brick.id, brick.colourCodes }; // O(B)

		auto bestItemIt = m_brickKeyToBestItemPairMap.find(brickKey); // O(1)
		if (bestItemIt != m_brickKeyToBestItemPairMap.end()) // found
		{
			const BestItemDataPair& currentBestItemPairRef = bestItemIt->second;

			uniqueBestItemIDs.emplace(currentBestItemPairRef.first.id); // O(logN)
			uniqueBestItemIDs.emplace(currentBestItemPairRef.second.id); // O(logN)
		}
		else
		{
			uniqueBestItemIDs.emplace(cInvalidId); // O(logN)
			// raise exception ???
		}
	}

	// 3. Check if there are best items covering as many of the bricks in the model as possible, to reduce the best item output list
	// Complexity Cost: O(U * M * logM), U - unique item count, M - model brick count, 

	// sort model brick list to ensure ascending order
	BrickList sortedModelBrickList = modelBrickList;
	std::sort(sortedModelBrickList.begin(), sortedModelBrickList.end()); // O(M * logM)

	for (const ItemID& itemID : uniqueBestItemIDs) // O(U)
	{
		auto idmIt = m_itemToItemDataMap.find(itemID); // O(1)
		if (idmIt != m_itemToItemDataMap.end()) // found
		{
			const auto& itemDataRef = idmIt->second;
			const BrickList& itemBrickList = itemDataRef.first;

			// 0 rule - skip Discontinued items
			if (itemDataRef.second.status == ItemStatus::Discontinued)
				continue;

			// Corner cases
			// 3.1 If model brick list matches in size the item brick list - we may have an opportinity to cover all model brick with just this item!
			// Complexity Cost: O(M * logM) + O(N * logN)
			if (itemBrickList.size() == sortedModelBrickList.size()) // if list size match
			{
				// sort item brick list to ensure ascending order
				BrickList sortedItemBrickList = itemBrickList;
				std::sort(sortedItemBrickList.begin(), sortedItemBrickList.end()); // O(N * logN)

				auto result = std::mismatch(sortedItemBrickList.begin(), sortedItemBrickList.end(), sortedModelBrickList.begin()); // O(N)
				// Checking list are equal or not
				if (result.first == sortedItemBrickList.end() && result.second == sortedModelBrickList.end()) // equal
				{
					resultOut.push_back(itemID); // O(1)
					return; //fast exit
				}
				//else if ((sortedItemBrickList.end() - result.first) >= sortedItemBrickList.size()) // at least 50% partial match - still counts
				//{
				//	resultOut.push_back(itemID);
				//}
			}

			// 3.2 Current best item has other model bricks too
			// Complexity Cost: O(B), B - brick count
			int idx = 0;
			BrickIDToIdxMap brickIDToIdxMap;
			for (const Brick& itemBrick : itemBrickList)
			{
				brickIDToIdxMap.emplace(itemBrick.id, idx++); // O(lobB)
			}

			int foundBricks = 0;
			for (const Brick& modelBrick : modelBrickList) // O(M)
			{
				auto brickIt = brickIDToIdxMap.find(modelBrick.id); // O(1)
				if (brickIt != brickIDToIdxMap.end()) // found
				{
					int idx = brickIt->second;
					if (modelBrick == itemBrickList[idx]) // brick match
					{
						foundBricks++;
					}
				}
			}

			if (foundBricks >= 1)
			{
				resultOut.push_back(itemID); //other cases - maybe not be the best matches
			}
		}
		else
		{
			// should nver reach this spot
			// raise error?
		}
	}

	// 4. Ensure result list has at list one itemID even if invalid
	if (resultOut.empty())
	{
		resultOut.push_back(cInvalidId);
	}
}
