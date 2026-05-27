/*
 * position_algorithms.c
 *
 *  Created on: Jun 30, 2025
 *      Author: lishilin
 */

#include "position_algorithms.h"
#include "math.h"

#define GRAVITATIONAL_ACC	9.81

// ȥ������������ͨ����ת���󽫼��ٶ�ת������������ϵ��
void remove_gravity(vect_3 *acc, double accx, double accy,
		double accz, double roll, double pitch, double yaw)
{
    double g_n[3] = {
        -GRAVITATIONAL_ACC * sin(pitch),
		GRAVITATIONAL_ACC * sin(roll) * cos(pitch),
		GRAVITATIONAL_ACC * cos(roll) * cos(pitch)
    };

    acc->x = accx - g_n[0];
    acc->y = accy - g_n[1];
    acc->z = accz - g_n[2];
}

/**
 * @brief Performs position integration using accelerometer data
 * 
 * This function integrates acceleration data to calculate velocity and position
 * using trapezoidal numerical integration. It updates the position structure
 * with new velocity and position offsets along all three axes (x, y, z).
 *
 * @param position Pointer to imu_position structure containing position, velocity and acceleration data
 * @param acc Pointer to vect_3 structure containing current acceleration values
 * @param dt Time step for integration in seconds
 *
 * @details The integration is performed using the trapezoidal rule:
 *          - Velocity is integrated from acceleration
 *          - Position is integrated from velocity
 *          Current acceleration values are stored for the next integration step
 */
void position_integrate(imu_position *position, vect_3 *acc, double dt)
{
	position->vel_x +=  (acc->x + position->accx) * 0.5 * dt;
	position->x_offset += position->vel_x * dt;
	position->accx = acc->x;

	position->vel_y +=  (acc->y + position->accy) * 0.5 * dt;
	position->y_offset += position->vel_y * dt;
	position->accy = acc->y;

	position->vel_z +=  (acc->z + position->accz) * 0.5 * dt;
	position->z_offset += position->vel_z * dt;
	position->accz = acc->z;
}

/**
 * @brief Zero velocity update (ZUPT) for inertial measurement unit (IMU) position data
 *
 * This function implements the zero velocity update algorithm which sets velocities
 * to zero when the acceleration magnitude is below a certain threshold.
 * This helps reduce drift in inertial navigation systems during stationary periods.
 *
 * @param position Pointer to imu_position structure containing IMU data and state
 * @param threshold Acceleration magnitude threshold below which ZUPT is applied
 *
 * The function:
 * 1. Calculates the norm (magnitude) of acceleration from X, Y, Z components
 * 2. If acceleration norm is below threshold, sets all velocity components to zero
 */
void zupt(imu_position *position, double threshold)
{
	double acc_norm;

	acc_norm = sqrt(position->accx * position->accx + position->accy * position->accy
			+ position->accz * position->accz);

	if (acc_norm < threshold) {
		position->vel_x = 0;
		position->vel_y = 0;
		position->vel_z = 0;
	}
}
