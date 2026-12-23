#pragma once

#include <math.h>
#include "..types.h"
#include "constants.h"

struct Orbit{
	double rising_node_longitude;
	double perigee_argument;
	spacemil_t large_halfaxis;
	double excentisity;

	bool direction;

	// calculating constants:
	
	double k;
	double f;
	
	spacemil_t p;
	spacemil_t focal_param;

	double middle_movement;
};


void orbit_constants_calc(Orbit* object, spaceweight_t m1, spaceweight_t m2);

double orbit_middle_anomaly_calc(double middle_movement, time_t t, time_t epohe);

double orbit_excentrisity_anomaly_calc(double excentrisity, double m);

spacemil_t orbit_distance_calc(spacemil_t large_halfaxis, double excentrisity, double excentrisity_anomaly);

double orbit_angle_speed_calc(spacemil_t focal_param, double excentrisity, double true_anomaly, spaceweight_t m1, spaceweight_t m2);
