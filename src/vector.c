#include "vector.h"

// float

Vector2f v2f_add(Vector2f a, Vector2f b){
	return (Vector2f){a.x + b.x, a.y + b.y};
}

Vector2f v2f_sub(Vector2f a, Vector2f b){
	return (Vector2f){a.x - b.x, a.y - b.y};
}

Vector2f v2f_mul(Vector2f a, float b){
	return (Vector2f){a.x * b, a.y * b};
}

Vector2f v2f_div(Vector2f a, float b){
	return (Vector2f){a.x / b, a.y / b};
}

Vector2f v2f_rotate(Vector2f a, float angle){
	return (Vector2f){
		cosf(angle) * a.x - sinf(angle) * a.y,
		sinf(angle) * a.x + cosf(angle) * a.y
	};
}

// double

Vector2d v2d_add(Vector2d a, Vector2d b){
	return (Vector2d){a.x + b.x, a.y + b.y};
}

Vector2d v2d_sub(Vector2d a, Vector2d b){
	return (Vector2d){a.x - b.x, a.y - b.y};
}

Vector2d v2d_mul(Vector2d a, double b){
	return (Vector2d){a.x * b, a.y * b};
}

Vector2d v2d_div(Vector2d a, double b){
	return (Vector2d){a.x / b, a.y / b};
}

Vector2d v2d_rotate(Vector2d a, double angle){
	return (Vector2d){
		cos(angle) * a.x - sin(angle) * a.y,
		sin(angle) * a.x + cos(angle) * a.y
	};
}
