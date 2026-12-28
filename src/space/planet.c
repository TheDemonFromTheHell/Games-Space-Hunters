#include "space/planet.h"

void planet_true_anomaly_update(Planet* planet){
	if(planet->orbit.direction){
		planet->true_anomaly -= planet->angle_speed;
	} else planet->true_anomaly += planet->angle_speed;

	// normalize
	if(planet->true_anomaly > 2 * M_PI)
		planet->true_anomaly -= 2 * M_PI;
	if(planet->true_anomaly < 0)
		planet->true_anomaly += 2 * M_PI;

	// angle speed update
	planet->angle_speed = orbit_angle_speed_calc(
		planet->orbit.angle_speed_c,
		planet->orbit.excentrisity,
		planet->true_anomaly
	) / CLOCKS_PER_SEC;
}

void planet_coordinations_update(Planet* planet, time_t t){
	double excentrisity_anomaly =
		orbit_excentrisity_anomaly_newton_calc(
			planet->orbit.excentrisity,
				orbit_middle_anomaly_calc(
					planet->orbit.middle_movement,
					t, planet->epohe
				)
		);

	Vector2d m = {
		cos(excentrisity_anomaly) - planet->orbit.excentrisity,
		planet->orbit.p * sin(excentrisity_anomaly)
	};
	
	planet->body.coordinates = (Vector2d){
		planet->orbit.k * m.x - planet->orbit.f * m.y,
		planet->orbit.f * m.x + planet->orbit.k * m.y
	};
	
	planet->body.coordinates = v2d_add(
		planet->body.coordinates,
		planet->orbit.centrebody->coordinates
	);
}

void planet_coordinations_angle_update(Planet* planet){
	double cos_ex_an =
		(1 - (1 - pow(planet->orbit.excentrisity, 2)) /
		(1 + planet->orbit.excentrisity *
		cos(planet->true_anomaly))) / planet->orbit.excentrisity
	;

	int8_t w;
	if(planet->true_anomaly <= M_PI) w = 1;
	else w = -1;

	Vector2d m = (Vector2d){
		cos_ex_an - planet->orbit.excentrisity,
		w * (planet->orbit.p * sin(acos(cos_ex_an)))
	};
	
	planet->body.coordinates = (Vector2d){
		planet->orbit.k * m.x - planet->orbit.f * m.y,
		planet->orbit.f * m.x + planet->orbit.k * m.y
	};

	planet->body.coordinates = v2d_add(
		planet->body.coordinates,
		planet->orbit.centrebody->coordinates
	);
}
