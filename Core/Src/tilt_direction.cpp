/*
 * tilt_direction.c
 *
 *  Created on: Nov 8, 2025
 *      Author: Toni
 */
#include <tilt_direction.hpp>

#include "mpu6050.h"

#include <cmath>
#include <stdio.h>

void initMPU6050() {
	MPU6050_Init(&hi2c1);
}

MPU6050_t get_accel_data() {
	MPU6050_t mpu;
	MPU6050_Read_Accel(&hi2c1, &mpu);

	return mpu;
}

TiltDirection getTiltDirection() {
	MPU6050_t data = get_accel_data();
	// Compute angles in degrees from accelerometer
	double pitch = atan2(data.Ax, sqrt(data.Ay * data.Ay + data.Az * data.Az)) * 180.0 / M_PI; // front/back
	double roll  = atan2(data.Ay, sqrt(data.Ax * data.Ax + data.Az * data.Az)) * 180.0 / M_PI; // left/right

	const double tiltThreshold = 15.0;

	// Decide direction based on dominant axis
	if (fabs(pitch) < tiltThreshold && fabs(roll) < tiltThreshold)
		return TiltDirection::TILT_NONE;

	if (fabs(pitch) > fabs(roll)) {
		if (pitch > tiltThreshold) {
			return TiltDirection::TILT_FRONT;
		}
		else if (pitch < -tiltThreshold) {
			return TiltDirection::TILT_BACK;
		}
	} else {
		if (roll > tiltThreshold) {
			return TiltDirection::TILT_LEFT;
		}
		else if (roll < -tiltThreshold) {
			return TiltDirection::TILT_RIGHT;

		}
	}

	return TiltDirection::TILT_NONE;
}

void printTiltDirection() {
	TiltDirection tilt = getTiltDirection();
	switch (tilt)
	      {
	          case TiltDirection::TILT_FRONT:
	              printf("FRONT\n");
	              break;
	          case TiltDirection::TILT_BACK:
	              printf("BACK\n");
	              break;
	          case TiltDirection::TILT_LEFT:
	              printf("LEFT\n");
	              break;
	          case TiltDirection::TILT_RIGHT:
	              printf("RIGHT\n");
	              break;
	          default:
	              printf("NONE\n");
	              break;
	      }
}

