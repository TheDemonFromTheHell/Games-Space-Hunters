#include "space/orbit.h"

int8_t sign(double v){
	if(v > 0) return 1;
	if(v < 0) return -1;
	return 0;
}

void orbit_constants_calc(Orbit* orbit, spaceweight_t m){
	double a = cos(orbit->rising_node_longitude);
	double b = sin(orbit->rising_node_longitude);
	
	double c = cos(orbit->perigee_argument);
	double d = sin(orbit->perigee_argument);
	
	orbit->k = orbit->large_halfaxis * (a * c - b * d);
	
	orbit->f = orbit->large_halfaxis * (b * c + a * d);

	double one_sub_exc_pow_2 = 1 - pow(orbit->excentrisity, 2);

	orbit->p = sqrt(one_sub_exc_pow_2);

	orbit->focal_param =
		orbit->large_halfaxis * one_sub_exc_pow_2;

	orbit->middle_movement = sqrt(
		(PH_G * (m + (*orbit->centrebody).weight) / pow(orbit->large_halfaxis, 3)
	);
}

double orbit_middle_anomaly_calc(double middle_movement, time_t t, time_t epohe){
	return middle_movement * (t - epohe);
}

double orbit_excentisity_anomaly_calc(double excentrisity, double m){
	double excentrisity_anomaly = m;
	for(typeof(ORBIT_ITERATIONS) i = 0; i < ORBIT_ITERATIONS; i++){
		excentrisity_anomaly = excentrisity * sin(excentrisity_anomaly) + m;
	}
	return excentrisity_anomaly;
}

double orbit_excentrisity_anomaly_newton_calc(double excentrisity, double m){
	double excentrisity_anomaly = m + ORBIT_DENBY * excentrisity * sign(sin(m));
	for(typeof(ORBIT_ITERATIONS) i = 0; i < ORBIT_INTERATIONS; i++){
		excentrisity_anomaly =
			excentrisity_anomaly - (excentrisity_anomaly - excentrisity * sin(excentrisity_anomaly) - m) / (1 - excentrisity * cos(excentrisity_anomaly));
	}
	return excentrisity_anomaly;
}

spacemil_t orbit_distance_calc(spacemil_t large_halfaxis, double excentrisity, double excentrisity_anomaly){
	return large_halfaxis * (1 - excentrisity * cos(excentrisity_anomaly));
}

double orbit_angle_speed_calc(spacemil_t focal_param, double excentrisity, double true_anomaly, spaceweight_t m1, spaceweight_t m2){
	return
		sqrt(PH_G * (m1 + m2) / pow(focal_param, 3)) *
		pow(1 + excentrisity * true_anomaly, 2)
	;
}

spacemil_t orbit_form_x(Orbit* orbit, double t){
	spacemil_t h = orbit->centrebody->x -
		orbit->large_halfaxis * orbit->excentrisity * cos(orbit->perigee_argument);
	return h + orbit->large_halfaxis * (
		cos(t) * cos(orbit->perigee_argument) -
		orbit->p * sin(t) * sin(orbit->perigee_argument)
	);
}

spacemil_t orbit_form_y(Orbit* orbit, double t){
	spacemil_t k = orbit->centrebody->y -
		orbit->large_halfaxis * orbit->excentrisity * sin(orbit->perigee_argument);
	return k + orbit->large_halfaxis * (
		cos(t) * sin(orbit->perigee_argument) +
		orbit->p * sin(t) * cos(orbit->perigee_argument)
	);
}
