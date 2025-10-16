#include <Driver_USART.h>
#include "cmsis_os.h"
#include <stdio.h>
#include <string.h>
#include "mp3.h"
#include "Driver_USART.h"

#define TAMANO_DATOS   8


extern ARM_DRIVER_USART Driver_USART0;
ARM_DRIVER_USART* USARTdrv = &Driver_USART0;

//extern osThreadId tid_myUART_Thread;
extern osThreadId tid_UART0TX_Thread;
extern osThreadId tid_UART0RX_Thread;

 char recibo[TAMANO_DATOS];
 char envio[TAMANO_DATOS];
 
  void cargar_comando_primeraCancion_UART0(void){
	 
	 envio[0] = 72;//0x7E
	 envio[1] = 79;//0xFF
	 envio[2] = 108;//0x06
	 envio[3] = 65;//0x03
	 envio[4] = 66;//0x00
	 envio[5] = 69;//0x00
	 envio[6] = 66;//0x02
	 envio[7] = 69;//0xEF
 
 }
	
 void myUSART_callback(uint32_t event){
  
  uint32_t mask;
  mask = ARM_USART_EVENT_RECEIVE_COMPLETE  |
         ARM_USART_EVENT_TRANSFER_COMPLETE |
         ARM_USART_EVENT_SEND_COMPLETE     |
         ARM_USART_EVENT_TX_COMPLETE       ;
  
  if (event & mask) {//se ha producido un evento de alguna de estas caracteristicas, generado por la uart
    /* Success: Wakeup Thread */
   // osSignalSet(tid_myUART_Thread, senial_evento_UART0);
    osSignalSet(tid_UART0RX_Thread,senial_evento_UART0);
  }

  if(event & ARM_USART_EVENT_RECEIVE_COMPLETE){
   osSignalSet(tid_UART0RX_Thread,senial_uart0_RECEIVE_COMPLETE);
  }

	if(event & ARM_USART_EVENT_TRANSFER_COMPLETE){
  
		osSignalSet(tid_UART0TX_Thread,senial_uart0_TRANSFER_COMPLETE);
		
  }

	if(event & ARM_USART_EVENT_SEND_COMPLETE){
  
    osSignalSet(tid_UART0TX_Thread,senial_uart0_SEND_COMPLETE);
		
  }

	if(event & ARM_USART_EVENT_TX_COMPLETE){
  
		osSignalSet(tid_UART0RX_Thread,senial_uart0_TX_COMPLETE);
		
  }
     
}
 
void enviar_UART0(void){

  USARTdrv->Send( envio, sizeof(envio)/sizeof(envio[0]));
  osSignalWait(senial_uart0_SEND_COMPLETE,osWaitForever);
  
} 

void recibir_UART0(void){
  
   USARTdrv->Receive(recibo,sizeof(recibo)/sizeof(recibo[0]));          /* Get byte from UART */
        osSignalWait(senial_uart0_RECEIVE_COMPLETE, osWaitForever);
  
	for(int i=0; i < TAMANO_DATOS; i++){
	
		envio[i]=recibo[i];
	
	}
	
	enviar_UART0();
	
}

void Init_UART0(void){

    USARTdrv->Initialize(myUSART_callback);
    USARTdrv->PowerControl(ARM_POWER_FULL);
    USARTdrv->Control(
        ARM_USART_MODE_ASYNCHRONOUS | 
        ARM_USART_DATA_BITS_8 | 
        ARM_USART_PARITY_NONE | 
        ARM_USART_STOP_BITS_1 , 9600);
  
      /* Enable Receiver and Transmitter lines */
    USARTdrv->Control (ARM_USART_CONTROL_TX, 1);
    USARTdrv->Control (ARM_USART_CONTROL_RX, 1);
 
}
	
 
