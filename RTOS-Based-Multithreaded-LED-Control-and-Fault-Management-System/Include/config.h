#ifndef CONFIG_H
#define CONFIG_H

#include "GPIO_defs.h"

#define NUM_STARTUP_FLASHES (5)
#define STARTUP_FLASH_DURATION (20)
#define MAX_ANGLE (30)

// Platform
// Select one compiler
// #define USING_AC5
#define USING_AC6

#define USING_RTOS

// Application Program
#define USE_ADC_SERVER 				(1)
#define USE_LCD_MUTEX_LEVEL  	(1) // Change to 2, 3 as you try out different mutex levels within the threads


// Show LCD communication activity on debug output // SOLUTION
#define SHOW_LCD_COMMS 1	// SOLUTION

// LCD and Graphics Optimizations
#define LCD_BUS_DEFAULTS_TO_DATA 1 
#define DRAW_LINE_RUNS_AS_RECTANGLES 1 
#define USE_TEXT_BITMAP_RUNS 1 

// I2C Configuration
#define READ_FULL_XYZ 1 
#define I2C_ICR_VALUE 0x20 

#endif // CONFIG_H
