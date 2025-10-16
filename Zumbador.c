//Zumbador (Proyecto Final) Jorge Garzón Jiménez / Julián Malagón Espinel

//Librerías de la placa

#include "LPC17xx.h"				
#include "GPIO_LPC17xx.h"		 
#include "PIN_LPC17xx.h"	

//Otras librerías

#include "osObjects.h"
#include "Zumbador.h"

//Función de inicialización del zumbador
void initZumbador(void){
	
 GPIO_SetDir(PUERTO_ZUMBADOR,PIN_ZUMBADOR,GPIO_DIR_OUTPUT);
 PIN_Configure(PUERTO_ZUMBADOR,PIN_ZUMBADOR,PIN_FUNC_1, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	
 LPC_PWM1 ->PCR = 0x0;
 LPC_PWM1->PR = PWMPRESCALE; 										//Resolución de 1 microsegundo
 LPC_PWM1->MR0 = 1000; 													//Periodo de 1 ms, con frecuencia de 1 KHz
 LPC_PWM1->MR1 = 500; 													//Pulsación por defecto de ancho 500 m
 LPC_PWM1->MCR = (1<<1); 												//Reseteo de PWM TC en la coincidencia con PWM1MR0
 LPC_PWM1->LER = (1<<0) | (1<<1); 							//Actualización de valores en MR0 y MR1
 LPC_PWM1->PCR = (1<<9); 												//Habilitación de la salida PWM
 LPC_PWM1->TCR = (1<<1); 												//Reseteo de PWM TC & PR
}

void sonido(void){
	 LPC_PWM1->MR0 = 1000; 
LPC_PWM1->TCR = (1<<0) | (1<<3); //enable counters and PWM Mode	
}
void pararSonido(void){
LPC_PWM1->TCR &= (0xFFFE);
}
void sonido_SD_desconectada(void){
 LPC_PWM1->MR0 = 10000; 
LPC_PWM1->TCR = (1<<0) | (1<<3); //enable counters and PWM Mode	
	
}
