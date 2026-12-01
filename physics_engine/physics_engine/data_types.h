#pragma once

#include <stdbool.h>
#include <raylib.h> // for Vector2 (should probably make it so this is not needed)

struct _Object // M after variables stands for METERS not MASS
{
	int numVertices;
	Vector2** vertices; // positions of the vertices of the object
	float** origVertAngles;
	float** origVertRadii;

	Vector2 minPartition; // the minimum and maximum x and y locations for the partition (for when an object spans multiple partitions)
	Vector2 maxPartition;


	float mass; // mass in kg
	float momentCM; // moment of inertia of center of mass (figure out how to derive this)

	Vector2 CMpos; // coords of CENTER OF MASS

	Vector2 posM; // coords of the object in METERS
	Vector2 velocityM;
	Vector2 accelerationM;
	Vector2 netForce; // net force of the object in NEWTONS

	float angularPos; // in radians
	float angularV;
	float angularA;
	float netTorque;

	// probably add pointer array to objects this object is colliding with
	

	bool gravityEnabled;
};
typedef struct _Object Object;