#include "world.h"

void InitWorld()
{
	InitObjects();
}

void UninitWorld()
{
	UninitObjects();
}

void Step()
{
	UpdateObjects();
}