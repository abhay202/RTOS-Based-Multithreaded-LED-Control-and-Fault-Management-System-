/*----------------------------------------------------------------------------
 *----------------------------------------------------------------------------*/
#include <MKL25Z4.h>
#include <stdio.h>
#include "math.h"
#include <cmsis_os2.h>

#include "GPIO_defs.h"
#include "threads.h"

#include "LCD.h"
#include "LCD_driver.h"
#include "font.h"

#include "LEDs.h"
#include "timers.h"
#include "sound.h"
#include "delay.h"
#include "profile.h"
#include "control.h"
#include "fault.h"

#include "I2C.h"
#include "MMA8451.h" 
#include "COP_WDT.h"

volatile CTL_MODE_E control_mode=DEF_CONTROL_MODE;
// extern void	test_acc_int(void);

/*----------------------------------------------------------------------------
  MAIN function
 *----------------------------------------------------------------------------*/

int main (void) {
	//Service_COP_WDT();
	Init_Debug_Signals();
	Init_RGB_LEDs();
	Control_RGB_LEDs(0,0,1);
	Service_COP_WDT();	
	
	LCD_Init();
	LCD_Text_Init(1);
	LCD_Erase();
	LCD_Text_PrintStr_RC(0,0, "Test Code");
	LCD_Text_PrintStr_RC(2,0, "Accel...");
	Service_COP_WDT();

	i2c_init();											// init I2C peripheral
//	test_acc_int();
	if (!init_mma()) {							// init accelerometer
		Control_RGB_LEDs(1,0,0);			// accel initialization failed, so turn on red error light
		while (1)
			;
	}
	LCD_Text_PrintStr_RC(2,9, "Done");
	Delay(250);
	LCD_Erase();

	Init_Buck_HBLED();
	osKernelInitialize();
	Fault_Init();
	Create_OS_Objects();
	osKernelStart();	
}
