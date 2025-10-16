
#include "LPC17xx.h"
#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "RTE_Device.h"
#include "I2C_LPC17xx.h"
#include "cmsis_os.h"   

extern ARM_DRIVER_I2C Driver_I2C2;
extern short value;
extern float temp;
extern float valorTemperatura;
extern uint8_t data[2];
extern uint8_t reg;

void leerTemperatura(void);
void Init_I2C(void);

