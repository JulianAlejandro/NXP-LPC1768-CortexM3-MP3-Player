
//Sensor de Temperatura (Proyecto Final) Jorge Garzón Jiménez / Julián Malagón Espinel

//Librerías de la placa

#include "LPC17xx.h"				
#include "GPIO_LPC17xx.h"		 
#include "PIN_LPC17xx.h"	
#include "RTE_Device.h"

//Librerías de periféricos y drivers I2C

#include "I2C_LPC17xx.h"		
#include "Driver_I2C.h"			

//Librerías de periféricos y drivers SPI

#include "SPI_LPC17xx.h"		
#include "Driver_SPI.h"			

//Otras librerías

#include <string.h>
#include <stdio.h>
#include "SensorTemperatura.h"

//Dirección esclavo I2C
#define DIR_Sensor 0x48										//adress 0x90 de acuerdo a MBEDApplicationBoard

//Driver I2C
extern ARM_DRIVER_I2C Driver_I2C2;
ARM_DRIVER_I2C * I2Cdrv = &Driver_I2C2;

//Variables del programa
uint8_t bufferSensor [10];								//Almacenamiento de datos del sensor de temperatura
uint16_t temperaturaHexadecimal=0x0000;		//Valor hexadecimal del dato del sensor
float valorTemperatura;										//Valor de la temperatura

//extern osMutexId i2c_mutex_id;

//Inicialización I2C  
void Init_I2C (void) {
 
  I2Cdrv->Initialize   (NULL); 																			//Sin función callback
  I2Cdrv->PowerControl (ARM_POWER_FULL);														//Control de energíaarrancamos el control de energía
  I2Cdrv->Control      (ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_FAST); //Velocidad de transmisión en 100 KHz de acuerdo al reloj CLK
  I2Cdrv->Control      (ARM_I2C_BUS_CLEAR, 0);											//Limpieza del bus de comunicación 
}

/* Función que realiza una lectura del sensor de temperatura y transforma el dato para poder ser representado en el LCD cuando el programa principal lo requiera */

void leerTemperatura(void){

	uint8_t DatoUnByte=0x00; 								//Dato para enviar el primer byte de información antes de la recepción de datos del sensor
	uint16_t SignoTemp=0x0000;							//Variable para conocer el signo de la temperatura recibida al ejecutar la acción I2C MasterReceive
	
	I2Cdrv->MasterTransmit(DIR_Sensor,&DatoUnByte,1,true);										//Transmisión de un byte para la activación del sensor de temperatura
	while (I2Cdrv->GetStatus().busy);
	I2Cdrv->MasterReceive(DIR_Sensor,bufferSensor,2,false);										//Recepción de datos y almacenamiento en el buffer
	while (I2Cdrv->GetStatus().busy);
	 
	temperaturaHexadecimal=((bufferSensor[0]<<8)|bufferSensor[1])>>5;
	SignoTemp=temperaturaHexadecimal>>10;
	if(SignoTemp==0x0000) valorTemperatura=temperaturaHexadecimal*0.125; 			//La resolución de la temperatura es de 0.125 grados
	else valorTemperatura=temperaturaHexadecimal*(-0.125);
}

