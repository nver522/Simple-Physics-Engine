#pragma once

#include "world.h"
#include "object_draw.h"
#include "space_partitioning_draw.h"
#include "mouse_drag.h"

void Init();
void Uninit();
void RunWindow(const char* title);
void Loop();

void Draw();
void DrawWorld();

void Update();