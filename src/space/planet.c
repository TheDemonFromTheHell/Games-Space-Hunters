#include "space/planet.h"

void planet_true_anomaly_update(Planet* planet){
	(*planet).true_anomaly += (*planet).angle_speed;

	// normalize
	if((*planet).true_anomaly > M_2_PI)
		(*planet).true_anomaly -= M_2_PI;
	if((*planet).true_anomaly < 0)
		(*planet).true_anomaly += M_2_PI;

	// angle speed update
	(*planet).angle_speed = orbit_angle_speed_calc(
		(*planet).orbit.focal_param,
		(*planet).orbit.excentrisity,
		(*planet).true_anomaly,
		(*planet).body.weight, (*(*planet).orbit.centrebody).weight
	);
}

void planet_coordinations_update(Planet* planet, time_t t){
	double excentrisity_anomaly =
		orbit_excentrisity_anomaly_calc(
			(*planet).orbit.excentrisity,
				orbit_middle_anomaly_calc(
					(*planet).orbit.middle_movement,
					t, (*planet).epohe
				)
		);

	Vector2d m = {
		cos(excentrisity_anomaly) - (*planet).orbit.excentrisity,
		(*planet).orbit.p * sin(excentrisity_anomaly)
	};
	
	(*planet).body.coordinates = {
		(*planet).orbit.k * m.x - (*planet).orbit.f * m.y,
		(*planet).orbit.f * m.x + (*planet).orbit.k * m.y
	};
	if((*planet).orbit.direction)
		(*planet).body.coordinates =
			v2d_mul((*planet).body.coordinates, -1);
	(*planet).body.coordinates = v2d_add(
		(*planet).body.coordinates,
		(*(*planet).orbit.centrebody).coordinates
	);
}
