#include "space_partitioning.h"

#include <stdio.h>

Vector2 GetPartition(Vector2* pos)
{
	Vector2 partitionPos;

	partitionPos.x = floor(pos->x / 60);
	partitionPos.y = floor(pos->y / 60);

	return partitionPos;
}

int GetPartitionX(float xPos)
{
	return floor(xPos / 60);
}

int GetPartitionY(float yPos)
{
	return floor(yPos / 60);
}

Vector2 GetMinimumPartition(Vector2** vertices, int numVertices)
{
	Vector2 minPartition;
	minPartition.x = GetPartitionX(GetMinimumX(vertices, numVertices));
	minPartition.y = GetPartitionY(GetMinimumY(vertices, numVertices));

	return minPartition;
}

Vector2 GetMaximumPartition(Vector2** vertices, int numVertices)
{
	Vector2 maxPartition;
	maxPartition.x = GetPartitionX(GetMaximumX(vertices, numVertices) - 1); // minus 1 to make it so if its on the right or bottom border it doesnt unnecessarily add more partitions
	maxPartition.y = GetPartitionY(GetMaximumY(vertices, numVertices) - 1);

	return maxPartition;
}

int PartitionToPx(int value)
{
	return value * partition_size;
}

bool IsInNeighboringPartition(Object* obj1, Object* obj2) // check if object is in neighboring x or y partition
{
	if (((obj1->maxPartition.x + 1 <= obj2->minPartition.x - 1) && (obj2->maxPartition.x + 1 <= obj1->minPartition.x - 1)) &&
		((obj1->maxPartition.y + 1 <= obj1->minPartition.y - 1) && (obj2->maxPartition.y + 1 <= obj1->minPartition.y - 1)))
	{
		printf("object is in neighboring partition of another object\n");
		return true;
	}

	return false;
}

void UpdatePartitions(Object* obj)
{
	obj->minPartition = GetMinimumPartition(obj->vertices, obj->numVertices);
	obj->maxPartition = GetMaximumPartition(obj->vertices, obj->numVertices);
}