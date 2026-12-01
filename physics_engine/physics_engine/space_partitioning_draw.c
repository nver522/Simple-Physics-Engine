#include "space_partitioning_draw.h"

void HighlightOccupiedPartitions(Object** objects, int numObjects)
{
	Color highlightColor = { 64, 20, 220, 20 }; // 20/256 transparent

	for (int i = 0; i < numObjects; i++) // loop through all objects
	{
		Object* obj = objects[i];

		Vector2 topLeft = { PartitionToPx(obj->minPartition.x), PartitionToPx(obj->minPartition.y) };
		Vector2 bottomRight = { PartitionToPx(obj->maxPartition.x + 1), PartitionToPx(obj->maxPartition.y + 1) }; // plus 1 so it draws to the next partition's top left coordinate or else it draws to the max partition's top left and misses out on the max partitions

		DrawRectangle(topLeft.x,
			topLeft.y,
			bottomRight.x - topLeft.x,	// width
			bottomRight.y - topLeft.y,	// height
			highlightColor);
	}
}

void DrawPartitionGrid(Object** objects, int numObjects)
{
	int minX = 0;
	int minY = 0;
	int maxX = 20; // only drawing 20 partitions in the x and y direction (will have to dynamically find values when using camera2d)
	int maxY = 20;
	Color partitionColor = DARKGRAY;

	for (int x = minX; x < maxX; x++)
	{
		DrawLine(PartitionToPx(x), // draw vertical line from min y partition to max y partition
			PartitionToPx(minY),
			PartitionToPx(x),
			PartitionToPx(maxY),
			partitionColor);
	}

	for (int y = minY; y < maxY; y++)
	{
		DrawLine(PartitionToPx(minX), // draw horizontal line from min x partition to max x partition
			PartitionToPx(y),
			PartitionToPx(maxX),
			PartitionToPx(y),
			partitionColor);
	}

	HighlightOccupiedPartitions(objects, numObjects);
}