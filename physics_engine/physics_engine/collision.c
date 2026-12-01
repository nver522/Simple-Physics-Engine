#include "collision.h"
#include <stdio.h>

// Positional correction to separate polygons
void resolvePenetration(Object* obj1, Object* obj2, Vector2* normal, float* penetration)
{
	const float percent = 0.8f; // penetration percentage to correct (bias)
	const float slop = 0.01f;   // penetration allowance/slop

	float correctionMagnitude = (*penetration - slop);
	if (correctionMagnitude < 0)
	{
		return;
	}
	correctionMagnitude = correctionMagnitude / (1.0f / obj1->mass + 1.0f / obj2->mass) * percent;

	Vector2 correction = vectorMultiply(*normal, correctionMagnitude);
	// Move each object away from each other proportional to their mass
	obj1->CMpos = vectorSubtract(obj1->CMpos, vectorMultiply(correction, 1.0f / obj1->mass));
	obj2->CMpos = vectorAdd(obj2->CMpos, vectorMultiply(correction, 1.0f / obj2->mass));
}

float vectorCross(Vector2 a, Vector2 b) // 2d cross product (gives a single number, used for torque and angular velocity)
{
	return a.x * b.y - a.y * b.x;
}

bool IsPointInsideObject(Object* obj, Vector2 point) // checks if a point is inside (or right on the edge of) a convex object
{
	for (int i = 0; i < obj->numVertices; i++) // loop through the edges of obj
	{
		Vector2 current = *(obj->vertices[i]);
		Vector2 next = *(obj->vertices[(i + 1) % obj->numVertices]);

		Vector2 edge = vectorSubtract(next, current);
		Vector2 axis = vectorNormalize(vectorPerp(edge)); // perpendicular to the edge

		float pointDistance = vectorDot(vectorSubtract(point, current), axis); // how far the point is from the edge
		float centerDistance = vectorDot(vectorSubtract(obj->CMpos, current), axis); // how far the center of mass is from the edge

		if (pointDistance * centerDistance < 0 && fabsf(pointDistance) > 0.5f) // if the point is on the other side of the edge from the center of mass (with half a pixel of leeway for points right on the edge)
		{
			return false;
		}
	}

	return true;
}

Vector2 GetContactPoint(Object* obj1, Object* obj2, Vector2* normal) // finds the point where the two objects are touching (in pixels)
{
	Vector2 contactPoint = { 0, 0 };
	int numContactPoints = 0;

	for (int i = 0; i < obj1->numVertices; i++) // loop through vertices of obj1 and add the ones that are inside obj2
	{
		if (IsPointInsideObject(obj2, *(obj1->vertices[i])))
		{
			contactPoint = vectorAdd(contactPoint, *(obj1->vertices[i]));
			numContactPoints++;
		}
	}

	for (int i = 0; i < obj2->numVertices; i++) // loop through vertices of obj2 and add the ones that are inside obj1
	{
		if (IsPointInsideObject(obj1, *(obj2->vertices[i])))
		{
			contactPoint = vectorAdd(contactPoint, *(obj2->vertices[i]));
			numContactPoints++;
		}
	}

	if (numContactPoints > 0) // contact point is the average of all the vertices that are inside the other object
	{
		return vectorMultiply(contactPoint, 1.0f / numContactPoints);
	}

	// if no vertices are inside the other object (only the edges are crossing), use the vertice of obj2 that is furthest towards obj1
	contactPoint = *(obj2->vertices[0]);
	float minProjection = vectorDot(contactPoint, *normal);

	for (int i = 1; i < obj2->numVertices; i++) // loop through the rest of obj2's vertices
	{
		float projection = vectorDot(*(obj2->vertices[i]), *normal);

		if (projection < minProjection) // if this vertice is further towards obj1
		{
			minProjection = projection;
			contactPoint = *(obj2->vertices[i]);
		}
	}

	return contactPoint;
}

// Resolves collision between two polygons using conservation of momentum
// The impulse is applied at the contact point, so it changes both the velocity and the rotation of each object
void resolveCollision(Object* obj1, Object* obj2, Vector2* normal, float* penetration, Vector2* contactPoint)
{
	// vectors from each center of mass to the contact point in meters (minus on y because y direction is down positive in pixels)
	Vector2 r1;
	r1.x = pxToM(contactPoint->x - obj1->CMpos.x);
	r1.y = -pxToM(contactPoint->y - obj1->CMpos.y);

	Vector2 r2;
	r2.x = pxToM(contactPoint->x - obj2->CMpos.x);
	r2.y = -pxToM(contactPoint->y - obj2->CMpos.y);

	// velocity of the contact point on each object = linear velocity + velocity from rotating (angular velocity * perpendicular of r)
	Vector2 contactVelocity1;
	contactVelocity1.x = obj1->velocityM.x - obj1->angularV * r1.y;
	contactVelocity1.y = obj1->velocityM.y + obj1->angularV * r1.x;

	Vector2 contactVelocity2;
	contactVelocity2.x = obj2->velocityM.x - obj2->angularV * r2.y;
	contactVelocity2.y = obj2->velocityM.y + obj2->angularV * r2.x;

	// Calculate relative velocity
	Vector2 relativeVelocity = vectorSubtract(contactVelocity2, contactVelocity1);

	// Calculate velocity along the normal
	float velAlongNormal = vectorDot(relativeVelocity, *normal);

	// Do not resolve if velocities are separating
	if (velAlongNormal > 0)
	{
		return;
	}

	// Coefficient of restitution (bounciness) - adjust as needed (0 = inelastic, 1 = elastic)
	float restitution = 0.5f;

	// how much the contact point is off center from each center of mass along the normal (more off center = more of the impulse goes into rotation)
	float r1CrossNormal = vectorCross(r1, *normal);
	float r2CrossNormal = vectorCross(r2, *normal);

	// Calculate impulse scalar
	float impulseScalar = -(1.0f + restitution) * velAlongNormal;
	impulseScalar /= (1.0f / obj1->mass + 1.0f / obj2->mass +
		(r1CrossNormal * r1CrossNormal) / obj1->momentCM +
		(r2CrossNormal * r2CrossNormal) / obj2->momentCM);

	// Calculate impulse vector
	Vector2 impulse = vectorMultiply(*normal, impulseScalar);

	// Apply impulse to each object's velocity: v += (impulse / mass)
	obj1->velocityM = vectorSubtract(obj1->velocityM, vectorMultiply(impulse, 1.0f / obj1->mass));
	obj2->velocityM = vectorAdd(obj2->velocityM, vectorMultiply(impulse, 1.0f / obj2->mass));

	// apply impulse to each object's angular velocity: angularV += (r x impulse) / moment of inertia
	obj1->angularV -= vectorCross(r1, impulse) / obj1->momentCM; // minus because obj1 gets pushed the opposite way
	obj2->angularV += vectorCross(r2, impulse) / obj2->momentCM;

	// Resolve penetration - positional correction to avoid sinking
	//resolvePenetration(obj1, obj2, normal, penetration);
}

// Check overlap between two projections on the axis. Returns overlap amount or 0 if no overlap.
float getOverlap(float minA, float maxA, float minB, float maxB)
{
	return fminf(maxA, maxB) - fmaxf(minA, minB);
}

// Project polygon vertices on an axis and get min, max scalar projections
void projectPolygon(Object* obj, Vector2 axis, float* min, float* max)
{
	*min = vectorDot(*(obj->vertices[0]), axis);
	*max = *min;

	for (int i = 1; i < obj->numVertices; i++)
	{
		float proj = vectorDot(*(obj->vertices[i]), axis);

		if (proj < *min)
		{
			*min = proj;
		}

		if (proj > *max)
		{
			*max = proj;
		}
	}
}

// SAT collision test between two convex polygons, returns true if intersecting,
// and outputs collision normal (outNormal) and penetration depth (outPenetration)
bool SATCollision(Object* obj1, Object* obj2, Vector2* outNormal, float* outPenetration)
{
	float minOverlap = FLT_MAX;
	Vector2 smallestAxis = { 0,0 };

	// Iterate edges of both polygons
	for (int shape = 0; shape < 2; shape++)
	{
		Object* obj;
		if (shape == 0) // use the edges of obj1 first, then the edges of obj2
		{
			obj = obj1;
		}
		else
		{
			obj = obj2;
		}

		for (int i = 0; i < obj->numVertices; i++)
		{
			Vector2 current = *(obj->vertices[i]);
			Vector2 next = *(obj->vertices[(i + 1) % obj->numVertices]);

			Vector2 edge = vectorSubtract(next, current);
			Vector2 axis = vectorNormalize(vectorPerp(edge));

			// Project both polygons on axis
			float minA, maxA, minB, maxB;
			projectPolygon(obj1, axis, &minA, &maxA);
			projectPolygon(obj2, axis, &minB, &maxB);

			// Calculate overlap
			float overlap = getOverlap(minA, maxA, minB, maxB);
			if (overlap <= 0)
			{
				// No collision
				return false;
			}
			else if (overlap < minOverlap)
			{
				minOverlap = overlap;
				smallestAxis = axis;

				// Determine normal direction from obj1 to obj2
				Vector2 d = vectorSubtract(obj2->CMpos, obj1->CMpos);
				if (vectorDot(d, smallestAxis) < 0)
				{
					smallestAxis = vectorMultiply(smallestAxis, -1);
				}
			}
		}
	}
	*outNormal = smallestAxis;
	*outPenetration = minOverlap;
	return true;
}



////////////////////////////////////////////////////////



void HandleCollisions(Object** objects, int numObjects)
{
	for (int i = 0; i < numObjects; i++)
	{
		for (int j = i + 1; j < numObjects; j++)
		{
			Vector2 normal;
			float penetration;
			bool IsColliding = SATCollision(objects[i], objects[j], &normal, &penetration);

			if (IsColliding)
			{
				Vector2 contactPoint = GetContactPoint(objects[i], objects[j], &normal); // get contact point before flipping the normal because the vertices are in pixels

				normal.y = -normal.y; // because y direction is down positive
				resolveCollision(objects[i], objects[j], &normal, &penetration, &contactPoint);
			}
		}
	}
}