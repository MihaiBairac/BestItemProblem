#pragma once
//A file just to get you started
//You are free to add additional files

#include <set>
#include <vector>
#include <tuple>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>

using ColourCode = int;
using BrickID = int;
using ItemID = int;
using ItemPrice = float;
using ColourCodeList = std::vector<ColourCode>;
using BrickIDList = std::vector<BrickID>;
using ItemIDList = std::vector<ItemID>;
using ItemIDSet = std::unordered_set<ItemID>;

static constexpr int cInvalidItemId = -1;

// NOTE! POD structs below have no default init/ctor to allow the compiler to provide one and be able to {} init in tests

// Brick - simplest building block
struct Brick
{
	BrickID id; //aka shape/geometry id

	// NOTE! Colour codes {1, 23} and {23, 1} are different, order does matter!
	// this vector can't be sorted!
	ColourCodeList colourCodes; // a Brick can have at least 1 colour code up to N codes

	// used for sorting in ascending order (by id)
	bool operator < (const Brick& other) const
	{
		return id < other.id;
	}

	bool operator == (const Brick& other) const
	{
		return id == other.id && colourCodes == other.colourCodes; // both id and colour code MUST match
	}

	// used by std::mismatch() API
	static bool brickComparetor(const Brick& first, const Brick& second)
	{
		return first.operator == (second);
	}
};

using BrickList = std::vector<Brick>;
using BrickSortedSet = std::set<Brick>; //sorted in asceding order
using BrickMap = std::unordered_map<BrickID, Brick>;

// Item - selling entity, can be simple or complex
struct Item
{
	ItemID id;
	BrickList bricks; // order of brick doesn't matter

	// NOTE! This sorting can be avoided with better data structre provided beforehand
	void sortBricksInIDAscendingOrder()
	{
		std::sort(bricks.begin(), bricks.end());
	}
};
using ItemList = std::vector<Item>;
using ItemMap = std::unordered_map<ItemID, Item>;

// Normal > Novelty > Outgoing,   Discontinued not be be used
enum class ItemStatus : uint8_t
{
	None = 0,
	Discontinued = 1,
	Outgoing = 2,
	Novelty = 3,
	Normal = 4,
};

// Master data only
struct MasterData
{
	ItemStatus status;
	ItemPrice price;
};

// Item id -> Master data
struct ItemMasterData
{
	ItemID id;
	MasterData masterData;
};
using ItemMasterDataList = std::vector<ItemMasterData>;
using ItemToMasterDataMap = std::unordered_map<ItemID, MasterData>;

// 3d Model - list of bricks, matching ONLY ONE Best Item
struct Model3D
{
	BrickList brickList;

	// This info below is not releveant for our problem
	// 3d positions of geometry
	// 3d orientation/rotation of the geometry
};
using Model3DList = std::vector<Model3D>;

/**
	Rules:
	- There are multiple ‘Items’ representing what is visually the same brick (same order of colour codes)
	- When an ‘Item’ is ‘Discontinued’ it is never made ‘Normal’ again, instead when we want to start producing the brick again a new ‘Item’ is created.
	- We don’t want to just remove ‘Discontinued’ ‘Items’ from our dataset because we want to support viewing older models and still have accurate information.
	- Our business rules dictate that new models should be made with items that have first the best status and second the lowest price.
	- Status Normal is better than Novelty, which is better than Outgoing.Discontinued items should not be used for new models.
**/

// This solution is my first understanding of the problem
// It basically solves a simplified version of the problem
// Tries to cover the model brick list with exact item matche, just 1 item

// Solution 1 - first attempt to solve the problem
// Upvote: simple logic
// Upvote: gets job done
// Downvote: needs to loop through all items to find solution, not optimum for very big data
class BestItemFinder_VOne
{
public:
	BestItemFinder_VOne(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList);
	~BestItemFinder_VOne() = default;

	// in: brickList - bricks from the needed 3d model to match an item
	// out: best item id to match those bricks according to the rules
	ItemID GetBestItem(const BrickList& modelBrickList);

private:
	ItemMap m_itemMap;
	ItemToMasterDataMap m_itemToMasterDataMap;
};

// ###########################################################################
// ###########################################################################

// Solution 2 - Improvement over Solution 1
// Upvote: simple-moderate logic
// Upvote: gets job done
// Downvote: ??
class BestItemFinder_VTwo
{
public:
	BestItemFinder_VTwo(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList);
	~BestItemFinder_VTwo() = default;

	// in: brickList - bricks from the needed 3d model to match an item
	// out: best item id to match those bricks according to the rules
	ItemID GetBestItem(const BrickList& modelBrickList);

private:
	using ItemData = std::tuple<BrickSortedSet, MasterData>;
	using ItemToItemDataMap = std::unordered_map<ItemID, ItemData>;
	using BrickCountToItemsMap = std::unordered_map<int, ItemIDSet>;

	ItemToItemDataMap m_itemToItemDataMap; // improvement -> combined 2 maps from Solution 1 into 1 map
	BrickCountToItemsMap m_brickCountToItemsMap; // map a brick list count to a set of item ids
};