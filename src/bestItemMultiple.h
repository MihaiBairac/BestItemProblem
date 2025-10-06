#pragma once
//A file just to get you started
//You are free to add additional files

#include <vector>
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

static constexpr int cInvalidId = -1;

// NOTE! POD structs below have no default init/ctor to allow the compiler to provide one and be able to {} init in tests

// Brick - simplest building block
struct Brick
{
	BrickID id; //aka shape/geometry id

	// NOTE! Colour codes {1, 23} and {23, 1} are different, order does matter!
	// this vector can't be sorted!
	ColourCodeList colourCodes; // a Brick can have at least 1 colour code up to K codes

	// used for sorting in ascending order (by id)
	bool operator < (const Brick& other) const
	{
		// O(1)
		return id < other.id;
	}

	bool operator == (const Brick& other) const
	{
		// O(K), K - colour count
		return id == other.id && colourCodes == other.colourCodes; // both id and colour code MUST match
	}
};

using BrickList = std::vector<Brick>;

// Item - selling entity, can be simple or complex
struct Item
{
	ItemID id;
	BrickList bricks; // order of brick doesn't matter
};
using ItemList = std::vector<Item>;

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

// This solution covers more ground
// It tries to cover the model brick list with the items it can find or no item at all

// Upvote: more complex logic
// Upvote: gets job done
// Upvote: doesn't require to loop through all items as it uses a smarter cache brick -> best items
class BestItemFinder_MultipleItems
{
public:
	BestItemFinder_MultipleItems(const ItemList& itemList, const ItemMasterDataList& itemMasterDataList);
	~BestItemFinder_MultipleItems() = default;

	// in: brickList - bricks from the needed 3d model to match with items
	// out: list of best items ids matching the models bricks according to the rule
	void GetBestMultipleItems(const BrickList& modelBrickList, ItemIDList& resultOut);

private:
	using ItemData = std::pair<BrickList, MasterData>;
	using ItemToItemDataMap = std::unordered_map<ItemID, ItemData>;

	// Brick Key is an identifier - unique for each brick
	// the BrickKeyHasher below ensures the BrickKey type is hashable
	using BrickKey = std::pair<BrickID, ColourCodeList>;

	struct ColourCodeListHasher
	{
		std::size_t operator()(const ColourCodeList& colourList) const
		{
			std::size_t seed = colourList.size(); // put list size in the seed too to avoid collisions
			for (auto x : colourList) // O(K), K - color count
			{
				x = ((x >> 16) ^ x) * 0x45d9f3b;
				x = ((x >> 16) ^ x) * 0x45d9f3b;
				x = (x >> 16) ^ x;
				seed ^= x + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			}
			return seed;
		}
	};

	struct BrickKeyHasher
	{
		// Complexity Cost: O(K), K - colour count
		std::size_t operator() (const BrickKey& key) const
		{
			BrickID brickID = key.first;
			const ColourCodeList& colourCodeList = key.second;

			ColourCodeListHasher coloursHasher;
			return std::hash<BrickID>{}(brickID) ^ coloursHasher(colourCodeList);
		}	
	};

	struct BrickKeyEqual
	{
		// Complexity Cost: O(N)
		bool operator()(const BrickKey& lhs, const BrickKey& rhs) const
		{
			return lhs.first == rhs.first && lhs.second == rhs.second; // both brick ids and colour codes MUST match!
		}
	};

	using BestItemDataPair = std::pair<ItemMasterData, ItemMasterData>; // caching best 2 items: 1st - with at least 2 bricks (more coverage), 2nd - 1 brick item
	using BrickKeyToBestItemPairMap = std::unordered_map<BrickKey, BestItemDataPair, BrickKeyHasher, BrickKeyEqual>; // brick key -> best item pair matching

	using BrickIDToIdxMap = std::unordered_map<BrickID, int>;

	ItemToItemDataMap m_itemToItemDataMap;
	BrickKeyToBestItemPairMap m_brickKeyToBestItemPairMap;
};