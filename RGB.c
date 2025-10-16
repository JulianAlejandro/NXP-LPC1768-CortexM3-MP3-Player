
#include "LPC17xx.h"
#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "RGB.h"

void Init_rgb(void){
GPIO_SetDir(port_rgb,B,GPIO_DIR_OUTPUT);
	GPIO_SetDir(port_rgb,G,GPIO_DIR_OUTPUT);
	GPIO_SetDir(port_rgb,R,GPIO_DIR_OUTPUT);
	
	GPIO_PinWrite(port_rgb,B,1);
	GPIO_PinWrite(port_rgb,G,1);
	GPIO_PinWrite(port_rgb,R,1);

}

void ledRGB_azul_on(void)
{
    GPIO_PinWrite(port_rgb,B,0); 
}

void ledRGB_morado_on(void)
{
   // LPC_PINCON->PINSEL4 = (1<<PWM_2) | (0<<PWM_3) | (1<<PWM_4); 
}

void ledRGB_verde_on(void)
{
 GPIO_PinWrite(port_rgb,G,0); 
}

void ledRGB_rojo_on(void)
{
  GPIO_PinWrite(port_rgb,R,0); 
}

void ledRGB_amarillo_on(void)
{  GPIO_PinWrite(port_rgb,R,0);
    GPIO_PinWrite(port_rgb,G,0);
	GPIO_PinWrite(port_rgb,B,0);
}

void ledRGB_All_Off(void)
{
  GPIO_PinWrite(port_rgb,B,1);
	GPIO_PinWrite(port_rgb,R,1);
	GPIO_PinWrite(port_rgb,G,1);
}
