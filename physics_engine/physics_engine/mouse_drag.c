#include "mouse_drag.h"
#include <stdio.h>

DragObject* dragObject; // object being dragged

void InitMouseDrag()
{
	dragObject = (DragObject*)malloc(sizeof(DragObject));
	dragObject->obj = NULL;
	dragObject->pointPos.x = 0;
	dragObject->pointPos.y = 0;
	dragObject->dragByCM = false;
}

void UninitMouseDrag()
{
	free(dragObject);
}

Object* GetDragObject()
{
	return dragObject;
}

bool SetDragObject()
{
	dragObject->obj = GetObject(GetMousePosition()); // get object that mouse is inside of (returns null if no object)

	if (dragObject->obj == NULL) // if did not click on an object
	{
		return false;
	}

	if (IsShowingCM())
	{
		dragObject->dragByCM = true;
	}
	else
	{
		dragObject->dragByCM = false;
	}

	SetDragPoint(dragObject, GetMousePosition());

	return true;
}

void RemoveDragObject()
{
	dragObject->obj = NULL;
}

bool IsDraggingObject()
{
	return dragObject->obj != NULL; // if dragObject is not empty
}

void SetDragPoint(DragObject* dragObj, Vector2 mousePos) // sets radius and angle of drag point
{
	if (dragObj->dragByCM) // the drag point is just the center of mass of dragObj->obj
	{
		return;
	}
	 
	dragObj->radius = Dist(mousePos, dragObj->obj->CMpos);
	dragObj->origAngle = 2 * PI - atan2((mousePos.y - dragObj->obj->CMpos.y), mousePos.x - dragObj->obj->CMpos.x) - dragObj->obj->angularPos; // subtract the current angular position to make it so if the object is already rotated, the angle will still be with respect to the center of mass
}

void UpdateDragPoint(DragObject* dragObj, Vector2 mousePos)
{
	if (dragObj->dragByCM)
	{
		dragObj->pointPos = dragObj->obj->CMpos;
		return;
	}

	float angle = dragObj->origAngle + dragObj->obj->angularPos;


	dragObj->pointPos.x = dragObj->obj->CMpos.x + dragObj->radius * cosf(angle);
	dragObj->pointPos.y = dragObj->obj->CMpos.y - dragObj->radius * sinf(angle); // minus because y is positive downwards
}

void ApplyMouseForce(DragObject* dragObject, Vector2 mousePos)
{
	int NPerMeter = 100;

	////////////////// linear forces

	float deltaX = mousePos.x - dragObject->pointPos.x;
	float deltaY = mousePos.y - dragObject->pointPos.y;

	dragObject->obj->netForce.x += pxToM(deltaX) * NPerMeter; // newtons per meter away from mouse
	dragObject->obj->netForce.y -= pxToM(deltaY) * NPerMeter; // newtons per meter away from mouse (minus because the positive direction is down)

	/////////////////// angular forces

	float distFromCM = Dist(dragObject->pointPos, dragObject->obj->CMpos);
	// float distPointToMouse = Dist(dragObject->pointPos, mousePos); // distance from drag point to mouse pos

	float deltaXCMToD = fabs(dragObject->pointPos.x - dragObject->obj->CMpos.x); // distance from center of mass to drag point
	float deltaYCMToD = fabs(dragObject->pointPos.y - dragObject->obj->CMpos.y);

	float deltaXDToM = dragObject->pointPos.x - mousePos.x; // distance from drag point to mouse pos
	float deltaYDToM = dragObject->pointPos.y - mousePos.y;


	// maybe rewrite this in terms of vector math and linear algebra? (this just adds a torque based on the x and y components of the force and where its acting from)
	// get torque on y axis
	if (dragObject->pointPos.y > dragObject->obj->CMpos.y) // if drag point is below the center of mass
	{
		dragObject->obj->netTorque -= (NPerMeter * pxToM(deltaXDToM)) * pxToM(deltaYCMToD);
	}
	else // if drag point is above the center of mass
	{
		dragObject->obj->netTorque += (NPerMeter * pxToM(deltaXDToM)) * pxToM(deltaYCMToD);
	}

	// get torque on x axis
	if (dragObject->pointPos.x > dragObject->obj->CMpos.x) // if drag point is to the right of the center of mass
	{
		dragObject->obj->netTorque += (NPerMeter * pxToM(deltaYDToM)) * pxToM(deltaXCMToD);
	}
	else // if drag point is to the left of the center of mass
	{
		dragObject->obj->netTorque -= (NPerMeter * pxToM(deltaYDToM)) * pxToM(deltaXCMToD);
	}
}

void DrawMouseForce(DragObject* dragObject, Vector2 mousePos)
{
	DrawLineEx(mousePos, dragObject->pointPos, 3, WHITE);
}

void UpdateDragObject()
{
	if (IsDraggingObject() == true)
	{
		UpdateDragPoint(dragObject, GetMousePosition());

		ApplyMouseForce(dragObject, GetMousePosition()); // apply force to drag object
	}
}