#pragma once

#include <malloc.h>
#include "input.h"
#include "data_types.h"
#include "globals.h"

float pxToM(float value); // convert pixels to meters using conversion value in globals.h
float mToPx(float value);

Vector2 vectorSubtract(Vector2 a, Vector2 b);
Vector2 vectorAdd(Vector2 a, Vector2 b);
Vector2 vectorMultiply(Vector2 a, float scalar);
float vectorDot(Vector2 a, Vector2 b);
float vectorLength(Vector2 a);
Vector2 vectorNormalize(Vector2 a);
Vector2 vectorPerp(Vector2 a);

Vector2 CalculateCenterOfMass(Vector2** vertices, int numVertices);

float GetMinimumX(Vector2** vertices, int numVertices);
float GetMaximumX(Vector2** vertices, int numVertices);
float GetMinimumY(Vector2** vertices, int numVertices);
float GetMaximumY(Vector2** vertices, int numVertices);

int GetHorizontalLineIntersections(Object* obj, Vector2 pos); // get number of intersections with obj's edges with raycast to the right of the point

float Dist(Vector2 pos1, Vector2 pos2);

float calculateMomentOfInertia(const Object* polygon);

void freeObject(Object* obj);