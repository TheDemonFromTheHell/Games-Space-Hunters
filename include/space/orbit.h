#pragma once

#include <math.h>
#include "constants.h"
#include "space_body.h"

typedef struct{
	double rising_node_longitude;
	double perigee_argument;
	spacemil_t large_halfaxis;
	double excentrisity;

	SpaceBody* centrebody;

	// calculating constants:
	
	double k;
	double f;
	
	time_t period;

	spacemil_t p;
	spacemil_t focal_param;

	double middle_movement;
} Orbit;

int8_t sign(double v);

double dmod(double a, double b);

double orbit_middle_anomaly_norm(double middle_anomaly);

void orbit_constants_calc(Orbit* orbit, spaceweight_t m);

double orbit_middle_anomaly_calc(double middle_movement, time_t t, time_t epohe);

double orbit_excentrisity_anomaly_calc(double excentrisity, double m);

double orbit_excentrisity_anomaly_newton_calc(double excentrisity, double m);

spacemil_t orbit_distance_calc(spacemil_t large_halfaxis, double excentrisity, double excentrisity_anomaly);

double orbit_angle_speed_calc(spacemil_t focal_param, double excentrisity, double true_anomaly, spaceweight_t m1, spaceweight_t m2);

spacemil_t orbit_form_x(Orbit* orbit, double t);

spacemil_t orbit_form_y(Orbit* orbit, double t);
