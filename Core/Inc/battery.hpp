/*
 * battery.hpp
 *
 *  Created on: Dec 20, 2025
 *      Author: peral
 */

#ifndef INC_BATTERY_HPP_
#define INC_BATTERY_HPP_

enum class BatteryLevel {
    LOW,
    MEDIUM,
    HIGH
};


BatteryLevel getBatteryLevel();


#endif /* INC_BATTERY_HPP_ */
