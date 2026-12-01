#pragma once

#include <malloc.h>
#include <math.h>
#include "object.h"

struct _DragObject // used as a high level interface to hold an object's point where its being dragged from
{
	Object* obj;
	float radius; // drag point radius away from center of mass
	float origAngle; // original drag point angle

	bool dragByCM; // if showCM is true when starting to drag the object, the object should be dragged by its center of mass

	Vector2 pointPos;
};
typedef struct _DragObject DragObject;

void InitMouseDrag();
void UninitMouseDrag();

Object* GetDragObject();
bool SetDragObject();
void RemoveDragObject();
bool IsDraggingObject();

void SetDragPoint(DragObject* dragObj, Vector2 mousePos);
void UpdateDragPoint(DragObject* dragObj, Vector2 mousePos);

void ApplyMouseForce(DragObject* dragObject, Vector2 mousePos);

void DrawMouseForce(DragObject* dragObject, Vector2 mousePos);

void UpdateDragObject();