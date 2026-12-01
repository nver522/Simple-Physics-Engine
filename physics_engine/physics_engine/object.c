#pragma once

#include "object.h"

Object** objects;
int numObjects;

void InitObjects()
{
	objects = NULL;
	numObjects = 0;

	AddObject(MakeBox(mToPx(1), mToPx(1), mToPx(5), mToPx(4), 5, false)); // temporary

	Vector2 tempVertices[] = { {587.89f, 364.31f}, {545.12f, 423.00f}, {476.78f, 401.10f}, {432.56f, 350.44f}, {460.95f, 287.89f}, {498.32f, 260.77f} }; // vertices have to make a convex shape (every corner has to point outwards)
	AddObject(MakePolygon(tempVertices, 6, 7, false));
}

void UninitObjects()
{
	for (int i = 0; i < numObjects; i++)
	{
		freeObject(objects[i]);
	}

	free(objects);
}

Object* MakePolygon(Vector2* vertices, int numVertices, float mass, bool gravityEnabled)
{
	Object* polygon = (Object*)malloc(sizeof(Object));
	polygon->vertices = (Vector2**)malloc(sizeof(Vector2*) * numVertices);

	polygon->numVertices = numVertices;

	for (int i = 0; i < numVertices; i++)
	{
		polygon->vertices[i] = (Vector2*)malloc(sizeof(Vector2));

		polygon->vertices[i]->x = vertices[i].x;
		polygon->vertices[i]->y = vertices[i].y;
	}

	polygon->CMpos = CalculateCenterOfMass(polygon->vertices, polygon->numVertices);

	polygon->origVertAngles = (float**)malloc(sizeof(float*) * polygon->numVertices);
	polygon->origVertRadii = (float**)malloc(sizeof(float*) * polygon->numVertices);
	for (int i = 0; i < polygon->numVertices; i++) // loop through all vertices and set angle of vertice to reference for rotation
	{
		Vector2* vert = polygon->vertices[i];
		float vertAngle = atan2(-(vert->y - polygon->CMpos.y), vert->x - polygon->CMpos.x); // atan range is -pi < x < pi

		polygon->origVertAngles[i] = (float*)malloc(sizeof(float));
		*polygon->origVertAngles[i] = vertAngle;


		float vertRadius = sqrtf(powf(polygon->vertices[i]->y - polygon->CMpos.y, 2) + powf(polygon->vertices[i]->x - polygon->CMpos.x, 2));

		polygon->origVertRadii[i] = (float*)malloc(sizeof(float));
		*polygon->origVertRadii[i] = vertRadius;
	}

	polygon->minPartition = GetMinimumPartition(polygon->vertices, polygon->numVertices);
	polygon->maxPartition = GetMaximumPartition(polygon->vertices, polygon->numVertices);

	polygon->mass = mass;
	polygon->momentCM = calculateMomentOfInertia(polygon);

	polygon->velocityM.x = 0;
	polygon->velocityM.y = 0;

	polygon->accelerationM.x = 0;
	polygon->accelerationM.y = 0;

	polygon->netForce.x = 0;
	polygon->netForce.y = 0;

	polygon->angularPos = 0;
	polygon->angularV = 0;
	polygon->angularA = 0;
	polygon->netTorque = 0;

	polygon->gravityEnabled = gravityEnabled;

	return polygon;
}

Object* MakeBox(int width, int height, int x, int y, float mass, bool gravityEnabled)
{
	Object* box = (Object*)malloc(sizeof(Object));


	box->numVertices = 4;
	box->vertices = (Vector2**)malloc(sizeof(Vector2*) * box->numVertices); // initalize box vertices

	Vector2* topLeft = (Vector2*)malloc(sizeof(Vector2));
	topLeft->x = x;
	topLeft->y = y;
	box->vertices[0] = topLeft; // top left

	Vector2* topRight = (Vector2*)malloc(sizeof(Vector2));
	topRight->x = x + width;
	topRight->y = y;
	box->vertices[1] = topRight; // top right

	Vector2* bottomRight = (Vector2*)malloc(sizeof(Vector2));
	bottomRight->x = x + width;
	bottomRight->y = y + height;
	box->vertices[2] = bottomRight; // bottom right

	Vector2* bottomLeft = (Vector2*)malloc(sizeof(Vector2));
	bottomLeft->x = x;
	bottomLeft->y = y + height;
	box->vertices[3] = bottomLeft; // bottom left


	box->minPartition = GetPartition(box->vertices[0]); // partition of top left vertice of box
	box->maxPartition = GetPartition(box->vertices[2]); // partition of bottom right vertice of box


	box->CMpos = CalculateCenterOfMass(box->vertices, box->numVertices);

	box->origVertAngles = (float**)malloc(sizeof(float*) * box->numVertices);
	box->origVertRadii = (float**)malloc(sizeof(float*) * box->numVertices);
	for (int i = 0; i < box->numVertices; i++) // loop through all vertices and set angle of vertice to reference for rotation
	{
		Vector2* vert = box->vertices[i];
		float vertAngle = atan2(-(vert->y - box->CMpos.y), vert->x - box->CMpos.x); // atan range is -pi < x < pi

		box->origVertAngles[i] = (float*)malloc(sizeof(float));
		*box->origVertAngles[i] = vertAngle;


		float vertRadius = sqrtf(powf(box->vertices[i]->y - box->CMpos.y, 2) + powf(box->vertices[i]->x - box->CMpos.x, 2));

		box->origVertRadii[i] = (float*)malloc(sizeof(float));
		*box->origVertRadii[i] = vertRadius;
	}

	box->mass = mass;
	box->momentCM = calculateMomentOfInertia(box);


	box->velocityM.x = 0;
	box->velocityM.y = 0;

	box->accelerationM.x = 0;
	box->accelerationM.y = 0;

	box->netForce.x = 0;
	box->netForce.y = 0;


	box->angularPos = 0;
	box->angularV = 0;
	box->angularA = 0;
	box->netTorque = 0;

	box->gravityEnabled = gravityEnabled;

	return box;
	// maybe add checks to see if x and y are outside bounds of the screen
}

void AddObject(Object* obj)
{
	Object** tempObjects = (Object**)malloc(sizeof(Object*) * (numObjects + 1));

	for (int i = 0; i < numObjects; i++) // add all current objects to new temp array
	{
		tempObjects[i] = objects[i];
	}
	tempObjects[numObjects] = obj; // add new object to temp array
	
	free(objects); // free objects array
	objects = tempObjects; // set objects array to temp array (replace objects array with the temp array)

	numObjects++;
}

void RemoveObject(int index) // untested
{
	Object** tempObjects = (Object**)malloc(sizeof(Object*) * (numObjects - 1));

	int curIndex = 0; // curIndex isnt incremented if i is on the index to be removed (this makes it so curIndex is relative to indices in the temp array)
	for (int i = 0; i < numObjects; i++) // add all current objects (except one to remove) to temp array
	{
		if (i == index) // if i is index of object to remove
			freeObject(objects[i]); // free object
			continue;

		tempObjects[curIndex] = objects[i]; // add object to temp array
		curIndex++;
	}

	free(objects); // free objects array
	objects = tempObjects; // set objects array to temp array (replace objects array with the temp array)

	numObjects--;
}

Object* GetObject(Vector2 mousePos) // returns null when no object found
{
	for (int i = 0; i < numObjects; i++)
	{
		Object* obj = objects[i];
		float minX = GetMinimumX(obj->vertices, obj->numVertices);
		float maxX = GetMaximumX(obj->vertices, obj->numVertices);
		float minY = GetMinimumY(obj->vertices, obj->numVertices);
		float maxY = GetMaximumY(obj->vertices, obj->numVertices);

		if (mousePos.x < minX || mousePos.x > maxX || // if object is not in box bounded region around polygon
			mousePos.y < minY || mousePos.y > maxY)
		{
			continue;
		}

		// make a horizontal line where the point is, and if it intersects the polygon and even number of times its not in the polygon, but if it intersects and odd number, it is in the polygon
		// check each edge to see if y value of point is greater than the min vertice y and less than the max vertice y to see if its intersecting

		int intersections = GetHorizontalLineIntersections(obj, mousePos);

		if (intersections % 2 == 1) // if intersections is odd, then the point is in the polygon
		{
			return obj;
		}
	}

	return NULL;
}

Object** GetObjects()
{
	return objects;
}

int GetNumObjects()
{
	return numObjects;
}

int GetObjectIndex(Object* object)
{
	// get index of object from object pointer
}

void UpdateObjects()
{
	for (int i = 0; i < numObjects; i++)
	{
		Object* obj = objects[i];

		UpdateForces(obj);

		UpdateTransformations(obj);

		obj->netForce.x = 0; // reset net force for next frame
		obj->netForce.y = 0;

		obj->netTorque = 0;


		UpdatePartitions(obj); // move this to world.c? ---------------------------------------------

		HandleCollisions(objects, numObjects);
	}
}

void UpdateForces(Object* obj)
{
	if (obj->gravityEnabled) // calculate net force every frame
	{
		obj->netForce.y += obj->mass * -9.8f; // weight force = mass * gravity
	}
}

void UpdateTransformations(Object* obj) // maybe add a variable for motion damping?
{
	float frameTime = GetFrameTime();

	////////// linear transformations

	obj->accelerationM.x = obj->netForce.x / obj->mass; // a = F/m
	obj->accelerationM.y = obj->netForce.y / obj->mass;

	obj->velocityM.x += obj->accelerationM.x * frameTime;
	obj->velocityM.y += obj->accelerationM.y * frameTime;

	Vector2 changeInPos;
	changeInPos.x = obj->velocityM.x * frameTime; // velocity * frameTime is how much the object has moved 
	changeInPos.y = obj->velocityM.y * frameTime;

	obj->CMpos.x += mToPx(changeInPos.x);
	obj->CMpos.y -= mToPx(changeInPos.y); // minus because positive direction is down

	for (int j = 0; j < obj->numVertices; j++) // loop through all vertices and increment their x and y value by the change in position
	{
		obj->vertices[j]->x += mToPx(changeInPos.x);
		obj->vertices[j]->y -= mToPx(changeInPos.y);
	}

	///////////// angular transformations

	obj->angularA = obj->netTorque / obj->momentCM;
	obj->angularV += obj->angularA * frameTime;

	obj->angularPos += obj->angularV * frameTime;
	obj->angularPos = fmodf(obj->angularPos, 2 * PI); // make angle in range of 0 <= x <= 2pi

	// vertice positions are calculated here every frame
	for (int j = 0; j < obj->numVertices; j++) // loop through all vertices and rotate their x and y value by the change in position
	{
		Vector2* vertPos = obj->vertices[j];

		float newAngle = *obj->origVertAngles[j] + obj->angularPos;
		
		obj->vertices[j]->x = obj->CMpos.x + *obj->origVertRadii[j] * cosf(newAngle);
		obj->vertices[j]->y = obj->CMpos.y - *obj->origVertRadii[j] * sinf(newAngle);
	}
}