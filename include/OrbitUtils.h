#pragma once
#include "Vector2D.h"
#include "Body.h"

Vector2D circularOrbitVelocity(const Body& planet, const Vector2D& satellitePos, bool clockwise = true, float G = 6.67430e-11f);