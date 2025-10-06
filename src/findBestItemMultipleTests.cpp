#include "catch2/catch.hpp"
#include "bestItemMultiple.h"

//example pseudo code scenario to get you started
//you probably want to make more fine grained & specific test scenarios than this
//do not spend your time making a random data generator
//write test scenarios with simple hard coded data that ensures your algorithms function as designed
//write test scenarios to show us you have analysed and are aware of the complexity and edge cases 
//it is better to have a failing test than no test at all


// Scenario 1
SCENARIO("Scenario 1 - Multiple - Simple")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 101, {0, 3} }); // brick00
		brickList.push_back({ 100, {3, 0} }); // brick01

		ItemList itemList;
		itemList.push_back({ 202, {brickList[0]} }); // item00
		itemList.push_back({ 200, {brickList[1], brickList[0]} }); // item01
		itemList.push_back({ 204, {brickList[0]} }); // item02
		itemList.push_back({ 201, {brickList[0], brickList[1]} }); // item03
		itemList.push_back({ 203, {brickList[0]} }); // item04

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, {ItemStatus::Normal, 4.99f } }); // masterData00
		masterDataList.push_back({ itemList[1].id, {ItemStatus::Novelty, 7.69f } }); // masterData01
		masterDataList.push_back({ itemList[2].id, {ItemStatus::Discontinued, 4.99f } }); // masterData02
		masterDataList.push_back({ itemList[3].id, {ItemStatus::Normal, 7.99f } }); // masterData03
		masterDataList.push_back({ itemList[4].id, {ItemStatus::Outgoing, 3.99f } }); // masterData04

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} }); // model00
		model3DList.push_back({ { brickList[1], brickList[0]} }); // model01
		model3DList.push_back({ { brickList[1]} }); // model02

		std::vector<ItemIDList> expectedItemIDs{ {itemList[0].id}, {itemList[3].id}, {cInvalidId} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 2
SCENARIO("Scenario 2 - Multiple - More bricks and items")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 100, {0, 5} });
		brickList.push_back({ 103, {2, 5, 6} });
		brickList.push_back({ 101, {1} });

		ItemList itemList;
		itemList.push_back({ 202, {brickList[0]} });
		itemList.push_back({ 207, {brickList[0], brickList[2]} });
		itemList.push_back({ 205, {brickList[1]} });
		itemList.push_back({ 209, {brickList[1], brickList[2]} });
		itemList.push_back({ 210, {brickList[2], brickList[0]} });
		itemList.push_back({ 208, {brickList[1], brickList[0]} });
		itemList.push_back({ 200, {brickList[1]} });
		itemList.push_back({ 203, {brickList[0], brickList[1]} });
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 201, {brickList[2], brickList[0]} });
		itemList.push_back({ 206, {brickList[1], brickList[2]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Outgoing, 10.99f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Novelty, 14.99f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Normal, 5.99f } });
		masterDataList.push_back({ itemList[3].id, { ItemStatus::Discontinued, 7.99f } });
		masterDataList.push_back({ itemList[4].id, { ItemStatus::Novelty, 16.99f } });
		masterDataList.push_back({ itemList[5].id, { ItemStatus::Outgoing, 11.99f } });
		masterDataList.push_back({ itemList[6].id, { ItemStatus::Normal, 4.99f } });
		masterDataList.push_back({ itemList[7].id, { ItemStatus::Outgoing, 9.99f } });
		masterDataList.push_back({ itemList[8].id, { ItemStatus::Novelty, 11.79f } });
		masterDataList.push_back({ itemList[9].id, { ItemStatus::Normal, 12.99f } });
		masterDataList.push_back({ itemList[10].id, { ItemStatus::Normal, 8.99f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });
		model3DList.push_back({ { brickList[1], brickList[0]} });
		model3DList.push_back({ { brickList[1]} });
		model3DList.push_back({ { brickList[2], brickList[1]} });
		model3DList.push_back({ { brickList[2]} });
		model3DList.push_back({ { brickList[0], brickList[2] } });

		std::vector<ItemIDList> expectedItemIDs{ {itemList[8].id}, {itemList[6].id, itemList[9].id, itemList[8].id}, {itemList[6].id}, {itemList[10].id}, {cInvalidId}, {itemList[9].id} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 3
SCENARIO("Scenario 3 - Multiple - Very close status & price items")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 101, {0, 5} });
		brickList.push_back({ 100, {1, 2} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 202, {brickList[0], brickList[1]} });
		itemList.push_back({ 201, {brickList[0]} });
		itemList.push_back({ 203, {brickList[1]} });
		itemList.push_back({ 200, {brickList[1]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 1.89f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Normal, 2.99f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Normal, 1.99f } });
		masterDataList.push_back({ itemList[3].id, { ItemStatus::Normal, 1.99f } });
		masterDataList.push_back({ itemList[4].id, { ItemStatus::Normal, 1.89f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });
		model3DList.push_back({ { brickList[1]} });
		model3DList.push_back({ { brickList[1], brickList[0]}});

		std::vector<ItemIDList> expectedItemIDs{ {itemList[0].id}, {itemList[4].id}, {itemList[4].id, itemList[0].id} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 4
SCENARIO("Scenario 4 - Multiple - Duplicate data in items")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 100, {2} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 202, {brickList[0]} });
		itemList.push_back({ 201, {brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Novelty, 1.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Discontinued, 1.5f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Novelty, 1.5f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });

		std::vector<ItemIDList> expectedItemIDs{ {itemList[2].id} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 5
SCENARIO("Scenario 5 - Multiple - Model covered only by 1 brick items")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 104, {2} });
		brickList.push_back({ 100, {4} });
		brickList.push_back({ 102, {5} });
		brickList.push_back({ 101, {1} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 201, {brickList[1]} });
		itemList.push_back({ 202, {brickList[2]} });
		itemList.push_back({ 200, {brickList[3]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Novelty, 1.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Novelty, 1.35f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Normal, 2.5f } });
		masterDataList.push_back({ itemList[3].id, { ItemStatus::Normal, 2.45f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0], brickList[1], brickList[2], brickList[3]} });

		std::vector<ItemIDList> expectedItemIDs{ {itemList[0].id, itemList[1].id, itemList[2].id, itemList[3].id} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 6
SCENARIO("Scenario 6 - Multiple - Not enough items to cover model")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 104, {2} });
		brickList.push_back({ 100, {4} });
		brickList.push_back({ 102, {5, 3} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 201, {brickList[1]} });
		itemList.push_back({ 202, {brickList[2], brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 1.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Normal, 1.35f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Normal, 2.5f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0], brickList[1], brickList[2]} });

		std::vector<ItemIDList> expectedItemIDs{ {itemList[0].id, itemList[1].id, itemList[2].id} }; // should this be valid or invalid ???

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 7
SCENARIO("Scenario 7 - Multiple - All items are discontinued")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 101, {3, 5} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 201, {brickList[0]} });
		itemList.push_back({ 202, {brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Discontinued, 1.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Discontinued, 1.35f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Discontinued, 2.5f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });

		std::vector<ItemIDList> expectedItemIDs{ {cInvalidId} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 8
SCENARIO("Scenario 8 - Multiple - Bricks with mistakes")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ cInvalidId, {3, 5} });
		brickList.push_back({ 103, {} });

		ItemList itemList;
		itemList.push_back({ 204, {brickList[0]} });
		itemList.push_back({ 201, {brickList[1]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 3.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Novelty, 4.35f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });

		std::vector<ItemIDList> expectedItemIDs{ {cInvalidId} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 9
SCENARIO("Scenario 9 - Multiple - Items with mistakes")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 100, {3, 5} });

		ItemList itemList;
		itemList.push_back({ cInvalidId, {brickList[0]} });
		itemList.push_back({ 201, {} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 2.5f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Normal, 1.35f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });

		std::vector<ItemIDList> expectedItemIDs{ {cInvalidId} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}

// Scenario 10
SCENARIO("Scenario 10 - Multiple - Model with mistakes")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 100, {3, 5} });

		ItemList itemList;
		itemList.push_back({ 200, {brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Outgoing, 20.5f } });

		Model3DList model3DList;
		model3DList.push_back({ {} });

		std::vector<ItemIDList> expectedItemIDs{ {cInvalidId} };

		THEN("Multiple - Find best items")
		{
			BestItemFinder_MultipleItems finderMultiple(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemIDList result;
				finderMultiple.GetBestMultipleItems(model.brickList, result);
				REQUIRE(result == expectedItemIDs[idx++]);
			}
		}
	}
}