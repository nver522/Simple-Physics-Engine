#include "window.h"

void Init()
{
	InitWorld();

	InitInput();

	InitMouseDrag();
}

void Uninit()
{
	UninitWorld();

	// make UninitInput() function if needed

	UninitMouseDrag();
}

void RunWindow(const char* title)
{
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, title);
	//SetTargetFPS(60);
}

void Loop()
{
	while (!WindowShouldClose())
	{
		Draw();
		Update();
	}
}

void Draw()
{
	ClearBackground(BLACK);

	BeginDrawing();

	DrawWorld();

	DrawFPS(0, 0);

	EndDrawing();
}

void DrawWorld()
{
	DrawObjects();

	if (IsDrawingPartitions() == true)
	{
		DrawPartitionGrid(GetObjects(), GetNumObjects());
	}

	if (IsDrawingDebugRay() == true)
	{
		DrawDebugHorizontalRay();
	}
}

void Update()
{
	HandleInput();

	UpdateDragObject();

	Step(); // world step
}