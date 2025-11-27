#pragma once
#include "Body.h"
#include "Vector2D.h"

void eulerStep(Body& satellite, const Body& planet, float G, float dt);
void rk4(); // will implement in future