#include "input.h"

bool showCM; // if showing centers of mass
bool drawDebugRay; // toggleable value that draws the debug horizontal rays if enabled (maybe rename to debugMode later)
bool drawPartitions; // toggeable value that draws the partitions if enabled

bool canDrawDebugRay; // true if debug ray can be drawn, false if it cannot

void InitInput()
{
	showCM = false;
	drawDebugRay = false;
	drawPartitions = false;
}

void HandleInput()
{
	HandleMouse();
	HandleKeys();
}

void HandleMouse()
{
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) // left mouse down
	{
		if (IsDraggingObject() == true) // if there is already an object being dragged
		{
			canDrawDebugRay = false;
			return;
		}

		canDrawDebugRay = true; // maybe add a toggle for this?
		
		if (SetDragObject())
		{
			// if clicking on object
		}

		// if not clicking on object
	}
	else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) // left mouse up
	{
		RemoveDragObject(); // remove object that is currently being dragged
	}
}

void HandleKeys()
{
	if (IsKeyPressed(KEY_C)) // toggle drag by CM
	{
		if (!showCM)
			showCM = true;
		else
			showCM = false;
	}

	if (IsKeyPressed(KEY_D))
	{
		if (!canDrawDebugRay)
			drawDebugRay = true;
		else
			drawDebugRay = false;
	}

	if (IsKeyPressed(KEY_P))
	{
		if (!drawPartitions)
			drawPartitions = true;
		else
			drawPartitions = false;
	}
}

bool IsShowingCM()
{
	return showCM;
}

bool IsDrawingDebugRay() // this entire debug ray thing is kinda buggy and pretty useless so maybe remove later
{
	return drawDebugRay && canDrawDebugRay; // if drawDebugRay is on 
}

bool IsDrawingPartitions()
{
	return drawPartitions;
}