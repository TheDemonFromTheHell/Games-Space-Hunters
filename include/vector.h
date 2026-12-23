#pragma once

#include <math.h>
#include "types.h"

// float

struct Vector2f{
	float x;
	float y;
};

struct Vector2f v2f_add(Vector2f a, Vector2f b);

struct Vector2f v2f_sub(Vector2f a, Vector2f b);

struct Vector2f v2f_mul(Vector2f a, float b);

struct Vector2f v2f_div(Vector2f a, float b);

struct Vector2f v2f_rotate(Vector2f a, float angle);

// double

struct Vector2d{
	double x;
	double y;
}

struct Vector2d v2d_add(Vector2d a, Vector2d b);

struct Vector2d v2d_sub(Vector2d a, Vector2d b);

struct Vector2d v2d_mul(Vector2d a, double b);

struct Vector2d v2d_div(Vector2d a, double b);

struct Vector2d v2d_rotate(Vector2d a, float angle);
