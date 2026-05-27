/*
 * position_algorithms.h
 *
 *  Created on: Jun 30, 2025
 *      Author: lishilin
 */

#ifndef SRC_POSITION_ALGORITHMS_H_
#define SRC_POSITION_ALGORITHMS_H_

typedef struct {
	double accx;
	double accy;
	double accz;
	double vel_x;
	double vel_y;
	double vel_z;
	double x_offset;
	double y_offset;
	double z_offset;
	double time;
} imu_position;

typedef struct {
	double x;
	double y;
	double z;
} vect_3;


void remove_gravity(vect_3 *acc, double accx, double accy,
		double accz, double roll, double pitch, double yaw);

void position_integrate(imu_position *position, vect_3 *acc, double dt);
void zupt(imu_position *position, double threshold);


#endif /* SRC_POSITION_ALGORITHMS_H_ */
