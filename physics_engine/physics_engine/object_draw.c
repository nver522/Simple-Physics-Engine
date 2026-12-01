#include "object_draw.h"
#include <stdio.h>

void DrawCentersOfMass(Object** objects, int numObjects)
{
	for (int i = 0; i < numObjects; i++)
	{
		Object* obj = objects[i];

		DrawCircle(obj->CMpos.x, obj->CMpos.y, 3, WHITE);
	}
}

void DrawDebugHorizontalRay()
{
	Object** objects = GetObjects();
	Vector2 mousePos = GetMousePosition();

	for (int i = 0; i < GetNumObjects(); i++)
	{
		Object* obj = objects[i];
		float minX = GetMinimumX(obj->vertices, obj->numVertices);
		float maxX = GetMaximumX(obj->vertices, obj->numVertices);
		float minY = GetMinimumY(obj->vertices, obj->numVertices);
		float maxY = GetMaximumY(obj->vertices, obj->numVertices);

		if (mousePos.x < minX || mousePos.x > maxX || // if object is not in box bounded region around polygon
			mousePos.y < minY || mousePos.y > maxY)
		{
			return NULL;
		}

		DrawLine(mousePos.x,
			mousePos.y,
			maxX,
			mousePos.y,
			RED);

		/////////////////////////

		// make a horizontal line where the point is, and if it intersects the polygon and even number of times its not in the polygon, but if it intersects and odd number, it is in the polygon
		// check each edge to see if y value of point is greater than the min vertice y and less than the max vertice y to see if its intersecting

		// int intersections = GetHorizontalLineIntersections(obj, mousePos);
		// printf("%d\n", intersections);
		// 
		// if (intersections % 2 == 1) // if intersections is odd, then the point is in the polygon
		// {
		// 	return obj;
		// }
	}
}

void DrawObjects()
{
	int numObjects = GetNumObjects();
	Object** objects = GetObjects();

	for (int i = 0; i < numObjects; i++)
	{
		Object* obj = objects[i];

		for (int j = 0; j < obj->numVertices - 1; j++) // draw lines between vertices
		{
			DrawLine(obj->vertices[j]->x,
				obj->vertices[j]->y,
				obj->vertices[j + 1]->x,
				obj->vertices[j + 1]->y,
				WHITE);
		}
		DrawLine(obj->vertices[obj->numVertices - 1]->x,
			obj->vertices[obj->numVertices - 1]->y, // draw line between last and first verticies
			obj->vertices[0]->x,
			obj->vertices[0]->y,
			WHITE);
	}

	if (IsShowingCM())
	{
		DrawCentersOfMass(objects, numObjects);
	}

	if (IsDraggingObject() == true)
	{
		DrawMouseForce(GetDragObject(), GetMousePosition());
	}
}