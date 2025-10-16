
//Librerías de la placa

#include "LPC17xx.h"				
#include "GPIO_LPC17xx.h"		 
#include "PIN_LPC17xx.h"	

//Definición de puertos y pines a usar por el programa

#define PUERTO_INT 	  		    0
#define PUERTO_ZUMBADOR 			2
#define PWMPRESCALE 			    24
#define PIN_ZUMBADOR          0 

extern void initZumbador(void);
extern void sonido(void);
extern void pararSonido(void);
extern void sonido_SD_desconectada(void);
