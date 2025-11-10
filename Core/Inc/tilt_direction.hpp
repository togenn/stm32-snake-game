/*
 * tilt_direction.h
 *
 *  Created on: Nov 8, 2025
 *      Author: Toni
 */

#ifndef INC_TILT_DIRECTION_HPP_
#define INC_TILT_DIRECTION_HPP_

enum class tiltDirection {
    TILT_NONE = 0,
    TILT_FRONT,
    TILT_BACK,
    TILT_LEFT,
    TILT_RIGHT
};

void init_mpu6050();
TiltDirection getTiltDirection();




#endif /* INC_TILT_DIRECTION_HPP_ */
