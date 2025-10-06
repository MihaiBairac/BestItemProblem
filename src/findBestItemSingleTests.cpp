#include "catch2/catch.hpp"
#include "bestItemSingle.h"

//example pseudo code scenario to get you started
//you probably want to make more fine grained & specific test scenarios than this
//do not spend your time making a random data generator
//write test scenarios with simple hard coded data that ensures your algorithms function as designed
//write test scenarios to show us you have analysed and are aware of the complexity and edge cases 
//it is better to have a failing test than no test at all

// Scenario 1
SCENARIO("Scenario 1 - Simple")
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

		ItemIDList expectedItemIDs{ itemList[0].id, itemList[3].id, cInvalidItemId };

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}

// Scenario 2
SCENARIO("Scenario 2 - More items")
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

		ItemIDList expectedItemIDs{ itemList[8].id, itemList[7].id, itemList[6].id, itemList[10].id, cInvalidItemId, itemList[9].id };

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}

// Scenario 3
SCENARIO("Scenario 3 - Complex 3d models")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 105, {6, 5, 4, 3, 2, 1} });
		brickList.push_back({ 102, {6, 5, 4, 3, 2} });
		brickList.push_back({ 100, {78, 12, 56, 87, 56, 32, 7, 23, 9, 90, 0, 56} });
		brickList.push_back({ 108, {78, 12, 56, 87, 56, 32} });
		brickList.push_back({ 104, {82, 54, 67, 10, 23, 99, 11, 56} });
		brickList.push_back({ 103, {82, 67, 10, 23, 99, 11, 56} });
		brickList.push_back({ 107, {1, 11, 11, 1111, 11111} });
		brickList.push_back({ 101, {2222, 222, 22, 2} });
		brickList.push_back({ 106, {9, 8, 12, 5, 7, 34, 77, 5} });

		ItemList itemList;
		itemList.push_back({ 202, { brickList[8], brickList[7], brickList[6], brickList[5], brickList[4], brickList[3], brickList[2], brickList[1], brickList[0]} });
		itemList.push_back({ 204, { brickList[8], brickList[7], brickList[6], brickList[5], brickList[4], brickList[3], brickList[2], brickList[1], brickList[0]} });
		itemList.push_back({ 206, { brickList[8], brickList[7], brickList[6], brickList[5], brickList[4], brickList[3], brickList[2], brickList[1], brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 24.89f } });
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Normal, 24.99f } });
		masterDataList.push_back({ itemList[2].id, { ItemStatus::Normal, 25.79f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[8], brickList[7], brickList[6], brickList[5], brickList[0], brickList[1], brickList[2], brickList[3], brickList[4]} });

		ItemIDList expectedItemIDs{ itemList[0].id };

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}

// Scenario 4
SCENARIO("Scenario 4 - Same status & price items")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 105, {6} });

		ItemList itemList;
		itemList.push_back({ 202, {brickList[0]} });
		itemList.push_back({ 203, {brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, { ItemStatus::Normal, 1.3f } }); // which item should be chosen???
		masterDataList.push_back({ itemList[1].id, { ItemStatus::Normal, 1.3f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0]} });

		ItemIDList expectedItemIDs{ itemList[1].id }; // algo chooses the last match even if they are the same

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}

// Scenario 5
SCENARIO("Scenario 5 - Brick list colour duplicates")
{
	GIVEN("Input data")
	{
		BrickList brickList;
		brickList.push_back({ 105, {6} });
		brickList.push_back({ 102, {6} }); // mistake, bricks should have different colours

		ItemList itemList;
		itemList.push_back({ 202, {brickList[1]} });
		itemList.push_back({ 203, {brickList[1], brickList[0]} });

		ItemMasterDataList masterDataList;
		masterDataList.push_back({ itemList[0].id, {ItemStatus::Outgoing, 0.99f } });
		masterDataList.push_back({ itemList[1].id, {ItemStatus::Outgoing, 0.88f } });

		Model3DList model3DList;
		model3DList.push_back({ { brickList[0], brickList[1]} });
		model3DList.push_back({ { brickList[1] } });

		ItemIDList expectedItemIDs{ itemList[1].id, itemList[0].id };

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}

// Scenario 6
SCENARIO("Scenario 6 - All items are discontinued")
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

		ItemIDList expectedItemIDs{ {cInvalidItemId} };

		THEN("V1 - Find best items")
		{
			BestItemFinder_VOne finderOne(itemList, masterDataList);

			int idx = 0;
			for (const Model3D& model : model3DList)
			{
				ItemID result = finderOne.GetBestItem(model.brickList);
				REQUIRE(result == expectedItemIDs[idx++]);
			}

			THEN("V2 - Find best items")
			{
				BestItemFinder_VTwo finderTwo(itemList, masterDataList);

				int idx = 0;
				for (const Model3D& model : model3DList)
				{
					ItemID result = finderTwo.GetBestItem(model.brickList);
					REQUIRE(result == expectedItemIDs[idx++]);
				}
			}
		}
	}
}