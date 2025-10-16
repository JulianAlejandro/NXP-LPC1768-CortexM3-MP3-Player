

#include <Driver_USART.h>
#include "cmsis_os.h"
#include <stdio.h>
#include <string.h>
#include "seniales.h"
#include "Driver_USART.h"

#define TAMANO_DATOS_recibo   10
#define TAMANO_DATOS_envio    8

#define TAMANO_DATOS_envioUART0 60              //Define para el tamaño de los mensajes 2*8*7 (tenemos tamaño de sobra)
#define TAMANO_DATOS_recibeUART0 60

extern ARM_DRIVER_USART Driver_USART3;          //USART del MP3
ARM_DRIVER_USART* USART3drv = &Driver_USART3;

extern ARM_DRIVER_USART Driver_USART0;          //USART del TeraTerm
ARM_DRIVER_USART* USART0drv = &Driver_USART0;

extern osThreadId tid_Thread_recibe_UART3;
extern osThreadId tid_Thread_PULSACIONES_Modo_Repro_PROG;
extern osThreadId tid_Thread_envio_UART0;
extern osThreadId tid_Thread_LCD_Modo_segundos;
extern osThreadId tid_Thread_NivelVolumen;
extern osThreadId tid_Thread_Reloj;

  uint8_t recibo_UART3[TAMANO_DATOS_recibo];    //Inicialización de los buffers de envío y recibo del MP3
  uint8_t envio_UART3[TAMANO_DATOS_envio];
	
	volatile char aux[TAMANO_DATOS_recibo]; //POSIBLE BORRADO
	
	void set_singleCycle(void){
    
		 envio_UART3[0] = 0x7E;   //0x7E
	   envio_UART3[1] = 0xFF;   //0xFF
	   envio_UART3[2] = 0x06;   //0x06
	   envio_UART3[3] = 0x17;   //0x03
	   envio_UART3[4] = 0x00;   //0x00
	   envio_UART3[5] = 0x00;   //0x00
	   envio_UART3[6] = 0x00;   //0x01
	   envio_UART3[7] = 0xEF;   //0xEF
	}
  
	void set_volumen(uint8_t volumen){
    
		if(volumen>30){volumen = 30;}
	   envio_UART3[0] = 0x7E;   //0x7E
	   envio_UART3[1] = 0xFF;   //0xFF
	   envio_UART3[2] = 0x06;   //0x06
	   envio_UART3[3] = 0x06;   //0x03
	   envio_UART3[4] = 0x00;   //0x00
	   envio_UART3[5] = 0x00;   //0x00
	   envio_UART3[6] = volumen;//0x01
	   envio_UART3[7] = 0xEF;   //0xEF
	}
	void wake_up_mode_UART3(void){
	
		 envio_UART3[0] = 0x7E;//0x7E
	   envio_UART3[1] = 0xFF;//0xFF
	   envio_UART3[2] = 0x06;//0x06
	   envio_UART3[3] = 0x0B;//0x03
	   envio_UART3[4] = 0x00;//0x00
	   envio_UART3[5] = 0x00;//0x00
	   envio_UART3[6] = 0x00;//0x01
	   envio_UART3[7] = 0xEF;//0xEF
	}
	
	void sleep_mode_UART3(void){
	
		 envio_UART3[0] = 0x7E;//0x7E
	   envio_UART3[1] = 0xFF;//0xFF
	   envio_UART3[2] = 0x06;//0x06
	   envio_UART3[3] = 0x0A;//0x03
	   envio_UART3[4] = 0x00;//0x00
	   envio_UART3[5] = 0x00;//0x00
	   envio_UART3[6] = 0x00;//0x01
	   envio_UART3[7] = 0xEF;//0xEF
	}
  
	void play_music_UART3(void){
	
		 envio_UART3[0] = 0x7E;//0x7E
	   envio_UART3[1] = 0xFF;//0xFF
	   envio_UART3[2] = 0x06;//0x06
	   envio_UART3[3] = 0x0D;//0x03
	   envio_UART3[4] = 0x00;//0x00
	   envio_UART3[5] = 0x00;//0x00
	   envio_UART3[6] = 0x00;//0x01
	   envio_UART3[7] = 0xEF;//0xEF
	}
	
	void reset_music_UART3(void){
		
	   envio_UART3[0] = 0x7E;//0x7E
	   envio_UART3[1] = 0xFF;//0xFF
	   envio_UART3[2] = 0x06;//0x06
	   envio_UART3[3] = 0x0C;//0x03
	   envio_UART3[4] = 0x00;//0x00
	   envio_UART3[5] = 0x00;//0x00
	   envio_UART3[6] = 0x00;//0x01
	   envio_UART3[7] = 0xEF;//0xEF
	}
  
	void pause_music_UART3(void){
	
	   envio_UART3[0] = 0x7E;//0x7E
	   envio_UART3[1] = 0xFF;//0xFF
	   envio_UART3[2] = 0x06;//0x06
	   envio_UART3[3] = 0x0E;//0x03
	   envio_UART3[4] = 0x00;//0x00
	   envio_UART3[5] = 0x00;//0x00
	   envio_UART3[6] = 0x00;//0x01
	   envio_UART3[7] = 0xEF;//0xEF
	}
 
  void cargar_comando_primeraCancion_UART3(void){
	 
	 envio_UART3[0] = 0x7E;//0x7E
	 envio_UART3[1] = 0xFF;//0xFF
	 envio_UART3[2] = 0x06;//0x06
	 envio_UART3[3] = 0x03;//0x03
	 envio_UART3[4] = 0x00;//0x00
	 envio_UART3[5] = 0x00;//0x00
	 envio_UART3[6] = 0x01;//0x01
	 envio_UART3[7] = 0xEF;//0xEF
 }
	
 void subir_volumen(void){
	 
	 envio_UART3[0] = 0x7E;//0x7E
	 envio_UART3[1] = 0xFF;//0xFF
	 envio_UART3[2] = 0x06;//0x06
	 envio_UART3[3] = 0x04;//0x03
	 envio_UART3[4] = 0x00;//0x00
	 envio_UART3[5] = 0x00;//0x00
	 envio_UART3[6] = 0x00;//0x01
	 envio_UART3[7] = 0xEF;//0xEF
 }
 
 void cargar_cancion_direccion(uint8_t CARPETA, uint8_t cancion){
 
 	 envio_UART3[0] = 0x7E;//0x7E
	 envio_UART3[1] = 0xFF;//0xFF
	 envio_UART3[2] = 0x06;//0x06
	 envio_UART3[3] = 0x0f;//0x03
	 envio_UART3[4] = 0x00;//0x00
	 envio_UART3[5] = CARPETA;//0x00   CARPETA
	 envio_UART3[6] = cancion;//0x01   NUMERO DE CANCION
	 envio_UART3[7] = 0xEF;//0xEF
 }
 
 void cargar_comando_segundaCancion_UART3(void){
 
 	 envio_UART3[0] = 0x7E;//0x7E
	 envio_UART3[1] = 0xFF;//0xFF
	 envio_UART3[2] = 0x06;//0x06
	 envio_UART3[3] = 0x03;//0x03
	 envio_UART3[4] = 0x00;//0x00
	 envio_UART3[5] = 0x00;//0x00
	 envio_UART3[6] = 0x02;//0x01
	 envio_UART3[7] = 0xEF;//0xEF
 }
 
 void bajar_volumen(void){
 
   envio_UART3[0] = 0x7E;//0x7E
	 envio_UART3[1] = 0xFF;//0xFF
	 envio_UART3[2] = 0x06;//0x06
	 envio_UART3[3] = 0x05;//0x03
	 envio_UART3[4] = 0x00;//0x00
	 envio_UART3[5] = 0x00;//0x00
	 envio_UART3[6] = 0x00;//0x01
	 envio_UART3[7] = 0xEF;//0xEF 
 }

 //Callback de la UART3
 void myUSART_callback2(uint32_t event){

  if(event & ARM_USART_EVENT_RECEIVE_COMPLETE){
    osSignalSet(tid_Thread_recibe_UART3,senial_uart3_RECEIVE_COMPLETE);
  }

	if(event & ARM_USART_EVENT_TRANSFER_COMPLETE){
		osSignalSet(tid_Thread_recibe_UART3,senial_uart3_TRANSFER_COMPLETE);
  }

	if(event & ARM_USART_EVENT_SEND_COMPLETE){
  
		osSignalSet(tid_Thread_recibe_UART3,senial_uart3_SEND_COMPLETE);
	  //esta señal es enviada solo al thread que se encarga de envio de datos 	
		osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_uart3_SEND_COMPLETE);
		osSignalSet(tid_Thread_LCD_Modo_segundos,senial_uart3_SEND_COMPLETE);
		osSignalSet(tid_Thread_NivelVolumen,senial_uart3_SEND_COMPLETE);
		
  }

	if(event & ARM_USART_EVENT_TX_COMPLETE){
		osSignalSet(tid_Thread_envio_UART0,senial_uart3_TX_COMPLETE);
  }
}
 
void enviar_UART3(void){
  USART3drv->Send( envio_UART3, sizeof(envio_UART3)/sizeof(envio_UART3[0]));
  osSignalWait(senial_uart3_SEND_COMPLETE,osWaitForever);
} 

void recibir_UART3(void){
  
   USART3drv->Receive(recibo_UART3,sizeof(recibo_UART3)/sizeof(recibo_UART3[0]));         
        osSignalWait(senial_uart3_RECEIVE_COMPLETE, osWaitForever);
	
	if(recibo_UART3[0]==0x7E && recibo_UART3[1] == 0xFF && recibo_UART3[2] == 0x06 && recibo_UART3[3] == 0x3B && recibo_UART3[4] == 0x00 && recibo_UART3[5] == 0x00 && recibo_UART3[6] == 0x02 && recibo_UART3[7] == 0xFE && recibo_UART3[8] == 0xBE && recibo_UART3[9] == 0xEF){
	
	osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_sd_desconectada);
	
	}
		if(recibo_UART3[0]==0x7E && recibo_UART3[1] == 0xFF && recibo_UART3[2] == 0x06 && recibo_UART3[3] == 0x3A && recibo_UART3[4] == 0x00 && recibo_UART3[5] == 0x00 && recibo_UART3[6] == 0x02 && recibo_UART3[7] == 0xFE && recibo_UART3[8] == 0xBF && recibo_UART3[9] == 0xEF){
	
	osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_sd_conectada);
	
	}
		if(recibo_UART3[0]==0x7E && recibo_UART3[1] == 0xFF && recibo_UART3[2] == 0x06 && recibo_UART3[3] == 0x40 && recibo_UART3[4] == 0x00 && recibo_UART3[5] == 0x00 && recibo_UART3[6] == 0x06 && recibo_UART3[7] == 0xFE && recibo_UART3[8] == 0xB5 && recibo_UART3[9] == 0xEF){
		
		osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG, senial_no_hay_cancion);
		
		}
	
		//EN CASO DE QUE HAYA UN MENSAJE DEL APARATO, SIEMPRE SE DETIENE LA CANCION, YA QUE ESTO SUPONE QUE HAYA SIDO DESCONECTADO EL SD O QUE ACABO LA CANCION
		osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_acabo_cancion);
}

//Inicialización de UART3 (MP3)
void Init_UART3(void){

    USART3drv->Initialize(myUSART_callback2);
    USART3drv->PowerControl(ARM_POWER_FULL);
    USART3drv->Control(
        ARM_USART_MODE_ASYNCHRONOUS | 
        ARM_USART_DATA_BITS_8 | 
        ARM_USART_PARITY_NONE | 
        ARM_USART_STOP_BITS_1 , 9600);

    USART3drv->Control (ARM_USART_CONTROL_TX, 1);
    USART3drv->Control (ARM_USART_CONTROL_RX, 1);
}

 void myUSART_callback(uint32_t event1){

	if(event1 & ARM_USART_EVENT_SEND_COMPLETE){
    osSignalSet(tid_Thread_envio_UART0,senial_uart0_SEND_COMPLETE);
  }
}
 
//Inicialización de UART0 (TeraTerm)
void Init_UART0(void){

    USART0drv->Initialize(myUSART_callback);
    USART0drv->PowerControl(ARM_POWER_FULL);
    USART0drv->Control(
        ARM_USART_MODE_ASYNCHRONOUS | 
        ARM_USART_DATA_BITS_8 | 
        ARM_USART_PARITY_NONE | 
        ARM_USART_STOP_BITS_1 , 9600);
  
    USART0drv->Control (ARM_USART_CONTROL_TX, 1);
    USART0drv->Control (ARM_USART_CONTROL_RX, 1);
 
}

//Muestra la hora por el Teraterm
 void funcionUART0ENVIOHORA(int horas,int minutos,int segundos,int ReciveEnvia_comando){
	 
 char envio[TAMANO_DATOS_envioUART0+4];
 char recibe[TAMANO_DATOS_recibeUART0];
	
	 if(ReciveEnvia_comando == 1){
	 sprintf(envio,"\n%.2d:%.2d:%.2d --> %02X %02X %02X %02X %02X %02X %02X %02X\n",horas,minutos,segundos,envio_UART3[0],envio_UART3[1],envio_UART3[2],envio_UART3[3],envio_UART3[4],envio_UART3[5],envio_UART3[6],envio_UART3[7]);
	 USART0drv->Send(envio,(sizeof(envio)/sizeof(envio[0])));
		  osSignalWait(senial_uart0_SEND_COMPLETE,osWaitForever);

	 }
	 if(ReciveEnvia_comando == 0){
	 sprintf(recibe,"\n%.2d:%.2d:%.2d --> %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X\n",horas,minutos,segundos,recibo_UART3[0],recibo_UART3[1],recibo_UART3[2],recibo_UART3[3],recibo_UART3[4],recibo_UART3[5],recibo_UART3[6],recibo_UART3[7],recibo_UART3[8],recibo_UART3[9]);
	 USART0drv->Send(recibe,(sizeof(recibe)/sizeof(recibe[0])));
		   osSignalWait(senial_uart0_SEND_COMPLETE,osWaitForever);

	 }

 }
