#include "osObjects.h"  
#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "LPC17xx.h"
#include "seniales.h"

extern osThreadId tid_Thread_Rebotes;
extern osThreadId tid_Thread_PULSACIONES_Modo_Repro_PROG;
extern osThreadId tid_Thread_Zumbador;


void EINT3_IRQHandler(void){

	 if(LPC_GPIOINT->IO0IntStatR & (1 << PIN_CENTER))
		{
      LPC_GPIOINT -> IO0IntEnR &= ~(1 << PIN_CENTER);           //deshabilitar flanco de subida
			osSignalSet(tid_Thread_Rebotes,senialRise_centre);        
			osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,Pulsador_CENTER);
			//osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
	}
    
	 if(LPC_GPIOINT->IO0IntStatR & (1 << PIN_UP))
		{
			LPC_GPIOINT -> IO0IntEnR &= ~(1 << PIN_UP);               //deshabilitar flanco de subida
      osSignalSet(tid_Thread_Rebotes,Senial_Rise);              
			osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,Pulsador_UP);
			osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
	}
    
	 if(LPC_GPIOINT->IO0IntStatR & (1 << PIN_DOWN))
		{
			LPC_GPIOINT -> IO0IntEnR &= ~(1 << PIN_DOWN);              //deshabilitar flanco de subida
      osSignalSet(tid_Thread_Rebotes,Senial_Rise);
			osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,Pulsador_DOWN);
      osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
		}
    
	if(LPC_GPIOINT->IO0IntStatR & (1 << PIN_RIGHT))
	{
			LPC_GPIOINT -> IO0IntEnR &= ~(1 << PIN_RIGHT);             //deshabilitar flanco de subida
      osSignalSet(tid_Thread_Rebotes,senial_Rise_Right);
			osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,Pulsador_RIGHT);
	    //osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
	}
  
	if(LPC_GPIOINT->IO0IntStatR & (1 << PIN_LEFT)){
      LPC_GPIOINT -> IO0IntEnR &= ~(1 << PIN_LEFT);                 //deshabilitamos flanco de subida 
      osSignalSet(tid_Thread_Rebotes,Senial_Rise); 
			osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,Pulsador_LEFT);
      osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);		
	}
  
	if(LPC_GPIOINT->IO0IntStatF & (1 << PIN_CENTER))
		{
			LPC_GPIOINT -> IO0IntEnF &= ~(1 << PIN_CENTER);
     	osSignalSet(tid_Thread_Rebotes,senialFall_centre);
	}
    
	if(LPC_GPIOINT->IO0IntStatF & (1 << PIN_UP))
		{
    LPC_GPIOINT -> IO0IntEnF &= ~(1 << PIN_UP);                   //deshabilitamos flanco de bajada 
		osSignalSet(tid_Thread_Rebotes,Senial_Fall);
	}
    
	if(LPC_GPIOINT->IO0IntStatF & (1 << PIN_DOWN))
		{
				LPC_GPIOINT -> IO0IntEnF &= ~(1 << PIN_DOWN);             //deshabilitamos flanco de bajada 
		osSignalSet(tid_Thread_Rebotes,Senial_Fall);
	}
    
	if(LPC_GPIOINT->IO0IntStatF & (1 << PIN_RIGHT))
	{
		LPC_GPIOINT -> IO0IntEnF &= ~(1 << PIN_RIGHT);                //deshabilitamos flanco de bajada 
		osSignalSet(tid_Thread_Rebotes,senial_Fall_Right);
	}
  
	if(LPC_GPIOINT->IO0IntStatF & (1 << PIN_LEFT)){
		LPC_GPIOINT -> IO0IntEnF &= ~(1 << PIN_LEFT);                 //deshabilitamos flanco de bajada 
		osSignalSet(tid_Thread_Rebotes,Senial_Fall);
	}
 
 LPC_GPIOINT -> IO0IntClr |= (1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);

 }
void Init_Joystick(void){ 
	
	GPIO_SetDir(PORT_LED, PIN_LED1,GPIO_DIR_OUTPUT);
	GPIO_SetDir(PORT_LED,PIN_LED2,GPIO_DIR_OUTPUT);
	GPIO_SetDir(PORT_LED,PIN_LED3,GPIO_DIR_OUTPUT);
  GPIO_SetDir(PORT_LED,PIN_LED4,GPIO_DIR_OUTPUT);
	
	GPIO_SetDir(PUERTO_INT,PIN_UP,GPIO_DIR_INPUT);
	GPIO_SetDir(PUERTO_INT,PIN_DOWN,GPIO_DIR_INPUT);
	GPIO_SetDir(PUERTO_INT,PIN_RIGHT,GPIO_DIR_INPUT);
	GPIO_SetDir(PUERTO_INT,PIN_LEFT,GPIO_DIR_INPUT);
	GPIO_SetDir(PUERTO_INT,PIN_CENTER,GPIO_DIR_INPUT); 
	
	//configuracion de pin para contralar joystick Up 
	PIN_Configure(PUERTO_INT,PIN_UP,PIN_FUNC_0, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	//configuracion de pin para contralar joystick Down  
	PIN_Configure(PUERTO_INT,PIN_DOWN,PIN_FUNC_0, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	//configuracion de pin para contralar joystick Right   
	PIN_Configure(PUERTO_INT,PIN_RIGHT,PIN_FUNC_0, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	//configuracion de pin para contralar joystick Left 
	PIN_Configure(PUERTO_INT,PIN_LEFT,PIN_FUNC_0, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	 	//configuracion de pin para contralar joystick center  
	PIN_Configure(PUERTO_INT,PIN_CENTER,PIN_FUNC_0, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	
		//configuracion de pines 
	LPC_GPIOINT -> IO0IntEnR |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT) |(1 << PIN_CENTER);//ponemos los pines necesarios a 1
	LPC_GPIOINT -> IO0IntEnF |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT) |(1 << PIN_CENTER);//ponemos los pines necesarios a 1

	
}



