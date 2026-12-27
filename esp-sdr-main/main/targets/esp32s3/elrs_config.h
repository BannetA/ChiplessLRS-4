/* Build settings. */
#pragma once

#define ELRS_OUTPUT_PWM 0  /* 0: CRSF on pin 1 (elrs_crsf.h), 1: servo PWM on pins 1 to 6 (elrs_servo.h) */
#define FOLLOW_AUTO_SF  6u /* packet rate: 6 is 250 Hz, 8 is 50 Hz */
