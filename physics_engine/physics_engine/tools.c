#include "tools.h"

float pxToM(float value)
{
	return value / ptom;
}

float mToPx(float value)
{
	return value * ptom;
}

Vector2 vectorSubtract(Vector2 a, Vector2 b)
{
	Vector2 result = { a.x - b.x, a.y - b.y };
	return result;
}

Vector2 vectorAdd(Vector2 a, Vector2 b)
{
	Vector2 result = { a.x + b.x, a.y + b.y };
	return result;
}

Vector2 vectorMultiply(Vector2 v, float scalar)
{
	Vector2 result = { v.x * scalar, v.y * scalar };
	return result;
}

float vectorDot(Vector2 a, Vector2 b)
{
	return a.x * b.x + a.y * b.y;
}

float vectorLength(Vector2 v)
{
	return sqrtf(v.x * v.x + v.y * v.y);
}

Vector2 vectorNormalize(Vector2 v)
{
	float len = vectorLength(v);

	if (len == 0.0f) return (Vector2) { 0, 0 };

	return vectorMultiply(v, 1.0f / len);
}

// Perpendicular (normal) vector pointing to the right of the edge direction (x,y) -> (y, -x)
Vector2 vectorPerp(Vector2 v)
{
	return (Vector2) { v.y, -v.x };
}

Vector2 CalculateCenterOfMass(Vector2** vertices, int numVertices)
{
	Vector2 CenterOfMass;
	float area = 0;
	float tempX = 0;
	float tempY = 0;

	Vector2 origin = *vertices[0]; // measure everything from the first vertice to keep the numbers small (more accurate floats)

	for (int i = 0; i < numVertices; i++) // find center of mass by splitting the polygon into triangles and weighting each triangle's center by its area (averaging the vertices only works for boxes and regular shapes)
	{
		Vector2 v1 = vectorSubtract(*vertices[i], origin);
		Vector2 v2 = vectorSubtract(*vertices[(i + 1) % numVertices], origin);

		float cross = v1.x * v2.y - v2.x * v1.y; // twice the area of the triangle between the origin and this edge

		area += cross;
		tempX += (v1.x + v2.x) * cross;
		tempY += (v1.y + v2.y) * cross;
	}
	area /= 2;

	CenterOfMass.x = origin.x + tempX / (6 * area);
	CenterOfMass.y = origin.y + tempY / (6 * area);

	return CenterOfMass;
}

float GetMinimumX(Vector2** vertices, int numVertices)
{
	float minimum = vertices[0]->x; // set minimum to first vertice's x value

	for (int i = 1; i < numVertices; i++) // loop through vertices
	{
		if (vertices[i]->x < minimum) // if current vertice's x value is less than current minimum, set minimum to current vertice's x value
		{
			minimum = vertices[i]->x;
		}
	}

	return minimum;
}

float GetMaximumX(Vector2** vertices, int numVertices)
{
	float maximum = vertices[0]->x; // set maximum to first vertice's x value

	for (int i = 1; i < numVertices; i++) // loop through vertices
	{
		if (vertices[i]->x > maximum) // if current vertice's x value is less than current maximum, set maximum to current vertice's x value
		{
			maximum = vertices[i]->x;
		}
	}

	return maximum;
}

float GetMinimumY(Vector2** vertices, int numVertices)
{
	float minimum = vertices[0]->y; // set minimum to first vertice's y value

	for (int i = 1; i < numVertices; i++) // loop through vertices
	{
		if (vertices[i]->y < minimum) // if current vertice's y value is less than current minimum, set minimum to current vertice's y value
		{
			minimum = vertices[i]->y;
		}
	}

	return minimum;
}

float GetMaximumY(Vector2** vertices, int numVertices)
{
	float maximum = vertices[0]->y; // set maximum to first vertice's y value

	for (int i = 1; i < numVertices; i++) // loop through vertices
	{
		if (vertices[i]->y > maximum) // if current vertice's y value is less than current maximum, set maximum to current vertice's y value
		{
			maximum = vertices[i]->y;
		}
	}

	return maximum;
}

int GetHorizontalLineIntersections(Object* obj, Vector2 pos) // draw a horizontal line to the right from the position given and count how many times it intersects with an edge of the polygon
{
	int intersections = 0;
	for (int i = 0; i < obj->numVertices; i++) {
		Vector2* v1 = obj->vertices[i];
		Vector2* v2 = obj->vertices[(i + 1) % obj->numVertices];

		// Check if edge straddles horizontal line at pos.y
		if ((v1->y > pos.y) != (v2->y > pos.y))
		{
			// Calculate intersection x
			float intersection_x = v1->x + (pos.y - v1->y) * (v2->x - v1->x) / (v2->y - v1->y);
			// Check if intersection is to the right of pos.x
			if (intersection_x > pos.x)
			{
				intersections++;
			}
		}
	}

	return intersections;
}

float Dist(Vector2 pos1, Vector2 pos2)
{
	return sqrt(pow(pos2.y - pos1.y, 2) + pow(pos2.x - pos1.x, 2));
}

// Calculate the polygon area in square meters using the shoelace formula
static float polygonAreaMeters(const Vector2** vertices, int numVertices)
{
	float area = 0.0f;
	for (int i = 0; i < numVertices; i++)
	{
		Vector2 v1 = *vertices[i];
		Vector2 v2 = *vertices[(i + 1) % numVertices];
		// Convert pixel to meters before calculating area
		float x1 = pxToM(v1.x);
		float y1 = pxToM(v1.y);
		float x2 = pxToM(v2.x);
		float y2 = pxToM(v2.y);
		area += (x1 * y2) - (x2 * y1);
	}
	return fabsf(area) * 0.5f;
}

// Calculate centroid of polygon in meters
static Vector2 polygonCentroidMeters(const Vector2** vertices, int numVertices)
{
	float cx = 0.0f, cy = 0.0f;
	float area = 0.0f;
	for (int i = 0; i < numVertices; i++)
	{
		Vector2 v1 = *vertices[i];
		Vector2 v2 = *vertices[(i + 1) % numVertices];
		float x1 = pxToM(v1.x);
		float y1 = pxToM(v1.y);
		float x2 = pxToM(v2.x);
		float y2 = pxToM(v2.y);
		float cross = (x1 * y2) - (x2 * y1);
		cx += (x1 + x2) * cross;
		cy += (y1 + y2) * cross;
		area += cross;
	}
	area *= 0.5f;
	cx /= (6.0f * area);
	cy /= (6.0f * area);
	Vector2 centroid = { cx, cy };
	return centroid;
}

// Calculate moment of inertia for the polygon about its centroid axis perpendicular to the plane
float calculateMomentOfInertia(const Object* polygon)
{
	const Vector2** vertices = polygon->vertices;
	int n = polygon->numVertices;

	Vector2 centroid = polygonCentroidMeters(vertices, n);

	float numerator = 0.0f;
	float denominator = 0.0f;

	for (int i = 0; i < n; i++)
	{
		Vector2 v1 = *vertices[i];
		Vector2 v2 = *vertices[(i + 1) % n];

		float x1 = pxToM(v1.x) - centroid.x;
		float y1 = pxToM(v1.y) - centroid.y;
		float x2 = pxToM(v2.x) - centroid.x;
		float y2 = pxToM(v2.y) - centroid.y;

		float cross = (x1 * y2) - (x2 * y1);
		float dot = (x1 * x1 + y1 * y1) + (x1 * x2 + y1 * y2) + (x2 * x2 + y2 * y2);

		numerator += cross * dot;
		denominator += cross;
	}

	// Area in meters squared
	float area = polygonAreaMeters(vertices, n);

	// Moment of inertia formula for polygon with uniform density:
	// I = (mass / (6 * area)) * numerator (where numerator accounts polygon shape)
	float momentOfInertia = (polygon->mass / 6.0f / area) * fabsf(numerator) / 2.0f;

	return momentOfInertia;
}



void freeObject(Object* obj)
{
	for (int i = 0; i < obj->numVertices; i++) // free vertices
	{
		free(obj->vertices[i]);

		for (int j = 0; j < obj->numVertices; j++)
		{
			free(obj->origVertAngles[j]);
			free(obj->origVertRadii[j]);
		}
		free(obj->origVertAngles);
		free(obj->origVertRadii);
	}

	free(obj); // free object
}