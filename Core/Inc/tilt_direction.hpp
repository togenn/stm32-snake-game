/*
 * tilt_direction.h
 *
 *  Created on: Nov 8, 2025
 *      Author: Toni
 */

#ifndef INC_TILT_DIRECTION_HPP_
#define INC_TILT_DIRECTION_HPP_

enum class TiltDirection {
    TILT_NONE = 0,
    TILT_FRONT,
    TILT_BACK,
    TILT_LEFT,
    TILT_RIGHT
};

void initMPU6050();
TiltDirection getTiltDirection();
void printTiltDirection();


#endif /* INC_TILT_DIRECTION_HPP_ */
