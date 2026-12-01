#pragma once

#include <malloc.h>
#include "data_types.h"
#include "globals.h"
#include "space_partitioning.h"
#include "collision.h"

void InitObjects();
void UninitObjects();

Object* MakePolygon(Vector2* vertices, int numVertices, float mass, bool gravityEnabled);
Object* MakeBox(int width, int height, int x, int y, float mass, bool gravity);

void AddObject(Object* box);
void RemoveObject(int index);

Object* GetObject(Vector2 mousePos);
Object** GetObjects();
int GetNumObjects();
int GetObjectIndex(Object* box);

void UpdateObjects();

void UpdateForces(Object* obj);
void UpdateTransformations(Object* obj);