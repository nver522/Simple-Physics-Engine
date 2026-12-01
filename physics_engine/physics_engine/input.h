#pragma once

#include "framework.h"
#include "mouse_drag.h"

void InitInput();
// void UninitInput();

void HandleInput();
void HandleMouse();
void HandleKeys();

bool IsShowingCM();
bool IsDrawingDebugRay(); // if debug ray for horizontal intersections should be drawn
bool IsDrawingPartitions(); // if drawing partitions is enabled