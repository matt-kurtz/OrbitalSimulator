#pragma once
#include "Body.h"
#include "Vector2D.h"

void eulerStep(Body& satellite, const Body& planet, float G, float dt);
void eulerStepMultipleBodies(std::vector<Body> &, const Body&, float, float);
void rk4(std::vector<Body> &, float, float); 