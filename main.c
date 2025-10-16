#include <Driver_USART.h>
#include "cmsis_os.h"
#include <stdio.h>
#include <string.h>
#include "mp3.h"
#include "Driver_USART.h"
#include "osObjects.h"                      

#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "LPC17xx.h"

//proeyecto SBM 2019/20 
//Julian Malagon Espinel 
//Jorge Garzon Jimenez

extern int Init_Thread(void);
extern void Init_UART0(void);
extern void Init_UART3(void);
extern void Init_Joystick(void);
extern void Init_LCD(void);
extern void Init_I2C(void);
extern void initZumbador(void);
extern void Init_rgb(void);

int main(void) {
  
  osKernelInitialize (); 	//Inicialización del sistema operativo
  NVIC_EnableIRQ(EINT3_IRQn);
  
	Init_Joystick();
	Init_UART0();
	Init_UART3();
	Init_LCD();
  Init_UART0();
	Init_I2C();
	Init_rgb();
  initZumbador();	
  Init_Thread();            //Inicialización de los hilos
  osKernelStart ();              

}
