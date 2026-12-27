/* Build settings. */
#pragma once

#define ELRS_OUTPUT_PWM 0  /* 0: CRSF, 1: servo PWM (elrs_servo.h). Pins are in the README. */
#define FOLLOW_AUTO_SF  6u /* packet rate: 6 is 250 Hz, 8 is 50 Hz. The ESP32-C3 only does 250 Hz. */
