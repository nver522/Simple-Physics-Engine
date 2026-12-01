#pragma once

#include <math.h>
#include "object.h"
#include "tools.h"
#include "globals.h"

Vector2 GetPartition(Vector2* pos); // returns a x and y value corresponding to the location of the partition
int GetPartitionX(float xPos);
int GetPartitionY(float yPos);

Vector2 GetMinimumPartition(Vector2** vertices, int numVertices); // get minimum and maximum partitions from object vertices
Vector2 GetMaximumPartition(Vector2** vertices, int numVertices);

int PartitionToPx(int value);
bool IsInNeighboringPartition(Object* obj1, Object* obj2);
void UpdatePartitions(Object* obj);