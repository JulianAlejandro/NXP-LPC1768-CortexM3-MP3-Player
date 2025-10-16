#include "LPC17xx.h"
#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "SPI_LPC17xx.h"
#include "Driver_SPI.h"
#include "Arial12x12.h"


#include <stdio.h>
#include <string.h>

#define PUERTO_RESET 0
#define PIN_RESET 8   			// DIP 6 P0.8 GPIO Output RESET LCD (reset)
#define PUERTO_A0 0
#define PIN_A0 6						// DIP 8	P0.6 GPIO Output A0 LCD (diferenciación entre dato o comando)
#define PUERTO_CS 0
#define PIN_CS 18						// DIP 11	P0.18 GPIO Output CS LCD (chip-select del LCD)

char buffer[512];
int posicionL1=0;
int posicionL2=0;

char frase1[128];
char frase2[128];

int L1 = 0;
int L2 = 0;

//Comandos necesarios para el funcionamiento del programa de acuerdo al driver SPI
extern ARM_DRIVER_SPI Driver_SPI1;				
ARM_DRIVER_SPI* SPIdrv = &Driver_SPI1;		

//Retardos variables en función de un parámetro que se le pasa a la función (en microsegundos)
void retardo(uint32_t microsegundos){
	
	int i=0;
	for (i=0; i<microsegundos; i++){}	
}	

void Init_LCD (void){
	SPIdrv->Initialize(NULL);										//Inicialización
	SPIdrv->PowerControl(ARM_POWER_FULL);				//Activación/alimentación del periférico SPI para realizar transferencia de datos y habilitación de las interrupciones(NVIC)
	
	/*Establecemos el periférico SPI como Master de la comunicación, la polaridad del reloj, en este caso con CPOL=1 y CPHA=1
		activo a nivel bajo y actuando en el flanco de subida, señalamos que la señal Cs es generada mediante software, con una información
		organizada de MSB a LSB. Establecemos también en la última sentencia una trama de 8 bits con una frecuencia de reloj de 20Mhz de acuerdo al enunciado */
	SPIdrv->Control( ARM_SPI_MODE_MASTER | ARM_SPI_CPOL1_CPHA1 | ARM_SPI_MSB_LSB | ARM_SPI_DATA_BITS(8),20000000);

	GPIO_PinWrite(PUERTO_RESET,PIN_RESET,0); // RESET ON
	retardo(10); // 10 ms
	GPIO_PinWrite(PUERTO_RESET,PIN_RESET,1); // RESET OFF
	retardo(150);	//150 ms
	
	GPIO_SetDir(PUERTO_RESET,PIN_RESET,GPIO_DIR_OUTPUT);
	GPIO_SetDir(PUERTO_A0,PIN_A0,GPIO_DIR_OUTPUT);
	GPIO_SetDir(PUERTO_CS,PIN_CS,GPIO_DIR_OUTPUT);
	
	PIN_Configure(PUERTO_RESET, PIN_RESET, PIN_FUNC_0, PIN_PINMODE_PULLUP, PIN_PINMODE_NORMAL);
	PIN_Configure(PUERTO_A0, PIN_A0, PIN_FUNC_0, PIN_PINMODE_PULLUP, PIN_PINMODE_NORMAL);
	PIN_Configure(PUERTO_CS, PIN_CS, PIN_FUNC_0, PIN_PINMODE_PULLUP, PIN_PINMODE_NORMAL);
}

//Función de escritura en el LCD (A0=1)
void wr_data(unsigned char data){
	
	GPIO_PinWrite(PUERTO_CS,PIN_CS,0);
	GPIO_PinWrite(PUERTO_A0,PIN_A0,1);				
	SPIdrv->Send(&data,sizeof(data));	
	GPIO_PinWrite(PUERTO_CS,PIN_CS,1);	
}
//Función de envio de comando al LCD (A0=0)
void wr_cmd(unsigned char cmd){	
	
	GPIO_PinWrite(PUERTO_CS,PIN_CS,0);
	GPIO_PinWrite(PUERTO_A0,PIN_A0,0);					
	SPIdrv->Send(&cmd,sizeof(cmd));
	GPIO_PinWrite(PUERTO_CS,PIN_CS,1);
}

//Función de reset del LCD con varios pasos
void LCD_reset(void){
	wr_cmd(0xAE);		//Display OFF
	wr_cmd(0xA2);		//Fija el valor de la relación de la tensión de polarización del LCD a 1/9 
	wr_cmd(0xA0);		//El direccionamiento de la RAM de datos del display es la normal
	wr_cmd(0xC8);		//El scan en las salidas COM es el normal
	wr_cmd(0x22);		//Fija la relación de resistencias interna a 2
	wr_cmd(0x2F);		//Power on
	wr_cmd(0x40);		//Display empieza en la línea 0
	wr_cmd(0xAF);		//Display ON	
	wr_cmd(0x81);		//Fija el contraste
	wr_cmd(0x17);		//Display all points normal
	wr_cmd(0xA6);		//LCD Display normal			
}

//Función para la carga de datos por páginas de la memoria del LCD
void copy_to_lcd(void){
	int i;
	wr_cmd(0x00); 		// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0x10); 		// 4 bits de la parte alta de la dirección a 0
	wr_cmd(0xB0);		 	// Pagina 0
	for(i=0;i<128;i++){
		wr_data(buffer[i]);
	}
	wr_cmd(0x00); 		// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0x10); 		// 4 bits de la parte alta de la dirección a 0
	wr_cmd(0xB1); 		// Pagina 1
	for(i=128;i<256;i++){
		wr_data(buffer[i]);
	}
	wr_cmd(0x00);			// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0x10);			// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0xB2); 		//Pagina 2
	for(i=256;i<384;i++){
		wr_data(buffer[i]);
	}
	wr_cmd(0x00);			// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0x10);			// 4 bits de la parte baja de la dirección a 0
	wr_cmd(0xB3); 		// Pagina 3
	for(i=384;i<512;i++){
		wr_data(buffer[i]);
	}
}

int EscribeLetra_L1(uint8_t letra){		//Función de escritura en las dos primeras páginas del LCD con la el archivo Arial12x12
	
	uint8_t i, valor1, valor2;
	uint16_t comienzo = 0;
	
	comienzo = 25  *(letra - ' ');		//El 25 indicaba el numero de caracteres, examen 2017 habia 70
	
	for(i=0; i<12; i++){							// < TrueType[comienzo]
		
		valor1 = Arial12x12[comienzo+i*2+1]; 		//en examen 2017 multiplicaban i por 3 ya que habia tres columnas
		valor2 = Arial12x12[comienzo+i*2+2];
		
		buffer[i+posicionL1] = valor1;
		buffer[i+128+posicionL1] = valor2;			//añadian i+256+posicionL1 = valor3
	}
	
	posicionL1 = posicionL1 + Arial12x12[comienzo];
	
	return 0;
}

int EscribeLetra_L2(uint8_t letra){		//Función de escritura en las dos últimas páginas del LCD con la el archivo Arial12x12
	
	uint8_t i, valor1, valor2;
	uint16_t comienzo = 0;
	
	comienzo = 25  *(letra - ' ');
	
	for(i=0; i<12; i++){
		
		valor1 = Arial12x12[comienzo+i*2+1];
		valor2 = Arial12x12[comienzo+i*2+2];
		
		buffer[i+256+posicionL2] = valor1;
		buffer[i+384+posicionL2] = valor2;
	}
	
	posicionL2 = posicionL2 + Arial12x12[comienzo];
	
	return 0;
}

void texto(char frase1[], char frase2[]){
	int i = 0;
	L1= strlen(frase1);
	L2= strlen(frase2);
	for(i =0; (i<L1); i++){
		EscribeLetra_L1(frase1[i]);
	}
	for(i =0; (i<L2); i++){
	  EscribeLetra_L2(frase2[i]);
	}
}
	
void resetBuffer(void){
	int i =0;
	for (i = 0; i < L1; i++){
		buffer[i] = 0x00;
	}
	posicionL1 = 0;
	posicionL2 = 0;
	}

