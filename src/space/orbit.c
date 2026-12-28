#include "space/orbit.h"

void orbit_constants_calc(Orbit* orbit, spaceweight_t m){
	double a = cos(orbit->rising_node_longitude);
	double b = sin(orbit->rising_node_longitude);
	
	double c = cos(orbit->perigee_argument);
	double d = sin(orbit->perigee_argument);
	
	orbit->k = orbit->large_halfaxis * (a * c - b * d);
	
	orbit->f = orbit->large_halfaxis * (b * c + a * d);

	double one_sub_exc_pow_2 = 1 - pow(orbit->excentrisity, 2);

	orbit->p = sqrt(one_sub_exc_pow_2);

	double mu = PH_G * (m + orbit->centrebody->weight);
	double focal_param = orbit->large_halfaxis * one_sub_exc_pow_2;
	
	for(uint8_t i = 0; i < 3; i++){
		mu /= focal_param;
	} orbit->angle_speed_c = sqrt(mu);

	orbit->middle_movement = sqrt(
		(PH_G * (m + orbit->centrebody->weight) / pow(orbit->large_halfaxis, 3)
	));

	orbit->period = (2 * M_PI) / orbit->middle_movement;
}

int8_t sign(double v){
	if(v > 0) return 1;
	if(v < 0) return -1;
	return 0;
}

double dmod(double a, double b){
	while(a >= b) a -= b;
	return a;
}

double orbit_middle_anomaly_norm(double middle_anomaly){
	return dmod((middle_anomaly + M_PI), (2 * M_PI)) - M_PI;
}

double orbit_middle_anomaly_calc(double middle_movement, time_t t, time_t epohe){
	return middle_movement * (t - epohe);
}

double orbit_excentrisity_anomaly_calc(double excentrisity, double m){
	double excentrisity_anomaly = m;
	for(uint8_t i = 0; i < ORBIT_ITERATIONS; i++){
		excentrisity_anomaly = excentrisity * sin(excentrisity_anomaly) + m;
	}
	return excentrisity_anomaly;
}

double orbit_excentrisity_anomaly_newton_calc(double excentrisity, double m){
	double excentrisity_anomaly = m + ORBIT_DENBY * excentrisity * sign(sin(m));
	for(uint8_t i = 0; i < ORBIT_ITERATIONS; i++){
		excentrisity_anomaly =
			excentrisity_anomaly - (excentrisity_anomaly - excentrisity * sin(excentrisity_anomaly) - m) / (1 - excentrisity * cos(excentrisity_anomaly));
	}
	return excentrisity_anomaly;
}

spacemil_t orbit_distance_calc(spacemil_t large_halfaxis, double excentrisity, double excentrisity_anomaly){
	return large_halfaxis * (1 - excentrisity * cos(excentrisity_anomaly));
}

double orbit_angle_speed_calc(double angle_speed_c, double excentrisity, double true_anomaly){
	return angle_speed_c * pow(1 + excentrisity * cos(true_anomaly), 2);
}

spacemil_t orbit_form_x(Orbit* orbit, double t){
	spacemil_t h = orbit->centrebody->coordinates.x -
		orbit->large_halfaxis * orbit->excentrisity * cos(orbit->perigee_argument);
	return h + orbit->large_halfaxis * (
		cos(t) * cos(orbit->perigee_argument) -
		orbit->p * sin(t) * sin(orbit->perigee_argument)
	);
}

spacemil_t orbit_form_y(Orbit* orbit, double t){
	spacemil_t k = orbit->centrebody->coordinates.y -
		orbit->large_halfaxis * orbit->excentrisity * sin(orbit->perigee_argument);
	return k + orbit->large_halfaxis * (
		cos(t) * sin(orbit->perigee_argument) +
		orbit->p * sin(t) * cos(orbit->perigee_argument)
	);
}
