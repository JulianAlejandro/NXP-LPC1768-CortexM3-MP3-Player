#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "LPC17xx.h"

#include "Driver_USART.h"
#include "cmsis_os.h"                   /* ARM::CMSIS:RTOS:Keil RTX */
#include <stdio.h>
#include <string.h>
#include "seniales.h"
#include "osObjects.h"                      

#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "RGB.h"
#include "SensorTemperatura.h"
#include "ADC_VOL.h"
#include "UART3.h"
#include "LCD.h"
#include "Zumbador.h"

#define CORTA  	0
#define LARGA  	1

#define REPOSO 0
#define REPRODUCCION 1
#define PROGRAMACION 2

#define HORAS 0
#define MINUTOS 1
#define SEGUNDOS 2

#define VERDE 0
#define AZUL  1
#define ROJO  2

#define BOTON_CENTRAL 0
#define BOTON_RIGHT 1
#define BOTON_NINGUNO 2

int flag_2seg_Right = 0;
int flag_2seg_centre = 0;
uint32_t exec = 1;
volatile int carpeta = 1;
volatile int cancion = 1;

int contador_Seg_cancion = 0;
int tiempo_Min_cancion = 0;
int tiempo_Seg_cancion = 0;

int Modo = REPOSO;                          //Inicializamos el modo a REPOSO

volatile uint32_t segundos = 0;            //Controla los segundos del reloj
volatile uint32_t minutos = 0;             //Controla los minutos del reloj
volatile uint32_t horas = 0;               //Controla las horas del reloj

int selectorHora = 0;                       //Selecciona que variable se está modificando actualmente en el modo PROGRAMACION

volatile int32_t volumen = 0;
int bloqueo_modo_reposo = 0;

int parpadeo_rgb_color = VERDE;
int tipo_boton;                             

//Thread del control de las pulsaciones en REPRODUCCION Y PROGRAMACION
void Thread_PULSACIONES_Modo_Repro_PROG(void const *argument);
osThreadId tid_Thread_PULSACIONES_Modo_Repro_PROG;
osThreadDef(Thread_PULSACIONES_Modo_Repro_PROG,osPriorityNormal,1,0);

//Thread del envío de información al TeraTerm
void Thread_envio_UART0(void const *argument);
osThreadId tid_Thread_envio_UART0;
osThreadDef(Thread_envio_UART0,osPriorityNormal,1,0);

//Thread de recepción del MP3
void Thread_recibe_UART3(void const *argument);
osThreadId tid_Thread_recibe_UART3;
osThreadDef (Thread_recibe_UART3, osPriorityNormal, 1, 0);
 
//Thread de representación en el LCD y gestión de modos
void Thread_LCD_Modo_segundos(void const* argument);
osThreadId tid_Thread_LCD_Modo_segundos;
osThreadDef(Thread_LCD_Modo_segundos,osPriorityNormal,1,0);

//Thread de la información de las horas, minutos y segundos
 void Thread_Reloj (void const *argument);
 osThreadId tid_Thread_Reloj;
 osThreadDef(Thread_Reloj,osPriorityNormal,1,0);

//Thread del zumbador
 void Thread_Zumbador (void const *argument);
 osThreadId tid_Thread_Zumbador;
 osThreadDef(Thread_Zumbador,osPriorityNormal,1,0);

//Thread de eliminación de rebotes del pulsador y generación de pulso_largo y pulso_corto
void Thread_Rebotes (void const *argument); 	
osThreadId tid_Thread_Rebotes; 
osThreadDef (Thread_Rebotes, osPriorityNormal, 1, 0); 

//Thread del potenciómetro para el control de volumen
void Thread_NivelVolumen(void const *argument);
osThreadId tid_Thread_NivelVolumen;
osThreadDef(Thread_NivelVolumen,osPriorityNormal,1,0);

//Callback para el control del parpadeo del RGB
void callback_Parpadeo_LED_RGB(void const* argument);
osTimerId tid_Parpadeo_LED_RGB;
osTimerDef(Parpadeo_LED_RGB,callback_Parpadeo_LED_RGB);

//Callback para el control de la longitud de la pulsación
void callbackDuracion(void const *argument);
osTimerId tid_DuracionPulsacion;
osTimerDef (timerDuracion, callbackDuracion); 

//Callback para el tiempo de reproducción de una canción
 void callback_tiempoCancion(void const *argument);
 osTimerId tid_tiempoCancion;
 osTimerDef(tiempoCancion, callback_tiempoCancion);
 
//Callback para el contador del reloj
 void callbackSegundosReloj(void const *argument);
 osTimerId tid_SegundosReloj;
 osTimerDef(SegundosReloj,callbackSegundosReloj);
 
//Callback de la representación del LCD 
 void callback_timer_representacion_LCD(void const *argument);
 osTimerId tid_timer_representacion_LCD;
 osTimerDef(timer_representacion_LCD,callback_timer_representacion_LCD);

//Inicialización de los hilos
int Init_Thread (void) {

   tid_Thread_envio_UART0 = osThreadCreate(osThread(Thread_envio_UART0),NULL);
	 tid_Thread_PULSACIONES_Modo_Repro_PROG = osThreadCreate(osThread(Thread_PULSACIONES_Modo_Repro_PROG),NULL);
   tid_Thread_LCD_Modo_segundos = osThreadCreate(osThread(Thread_LCD_Modo_segundos),NULL); 
	 tid_Thread_recibe_UART3 = osThreadCreate(osThread(Thread_recibe_UART3),NULL);
   tid_Thread_Rebotes = osThreadCreate (osThread(Thread_Rebotes), NULL);
   tid_Thread_Reloj = osThreadCreate(osThread(Thread_Reloj),NULL);
	 tid_Thread_Zumbador = osThreadCreate(osThread(Thread_Zumbador),NULL); 
   tid_Thread_NivelVolumen = osThreadCreate(osThread(Thread_NivelVolumen),NULL);
  
	 tid_Parpadeo_LED_RGB = osTimerCreate(osTimer(Parpadeo_LED_RGB),osTimerPeriodic,&exec);
   tid_DuracionPulsacion = osTimerCreate(osTimer(timerDuracion),osTimerPeriodic,&exec);
   tid_tiempoCancion = osTimerCreate(osTimer(tiempoCancion),osTimerPeriodic,&exec);
	 tid_SegundosReloj = osTimerCreate(osTimer(SegundosReloj),osTimerPeriodic,&exec);
	 tid_timer_representacion_LCD = osTimerCreate(osTimer(timer_representacion_LCD),osTimerPeriodic,&exec);
	
  if (!tid_timer_representacion_LCD | !tid_Thread_LCD_Modo_segundos | !tid_SegundosReloj | 
		  !tid_tiempoCancion | !tid_DuracionPulsacion | !tid_Thread_Rebotes  | 
    	!tid_Thread_recibe_UART3 | !tid_Thread_envio_UART0 | 
	    !tid_Thread_Reloj | !tid_Thread_PULSACIONES_Modo_Repro_PROG | !tid_Thread_Zumbador | !tid_Thread_NivelVolumen |
	    !tid_Parpadeo_LED_RGB) return(-1);
  
  return(0);
}

void callback_timer_representacion_LCD(void const *argument){
	osSignalSet(tid_Thread_LCD_Modo_segundos,senial_timer_representacion_LCD);
}

void Thread_LCD_Modo_segundos(void const *argument){
	osEvent event;
	osTimerStart(tid_timer_representacion_LCD,500);
  
while(1){
  event = osSignalWait(0,osWaitForever);
  if(event.value.signals == senial_timer_representacion_LCD ){
			leerTemperatura();
    
		if(Modo == REPOSO){
					resetBuffer();
					sprintf(frase1," SBM 2019  T=%2.2f*C", valorTemperatura);
					sprintf(frase2,"      %.2d:%.2d:%.2d       ",horas,minutos,segundos);
					texto(frase1, frase2);
					copy_to_lcd();
					resetBuffer();

					GPIO_PinWrite(PORT_LED,PIN_LED1,1);
					GPIO_PinWrite(PORT_LED,PIN_LED2,0);
					GPIO_PinWrite(PORT_LED,PIN_LED3,0);
      }
    
		if(Modo == REPRODUCCION){
          resetBuffer();
					sprintf(frase1,"   F :%d C :%d  Vol:%d     ",carpeta,cancion,volumen);
					sprintf(frase2,"      T %.2d:%.2d       ",tiempo_Min_cancion,tiempo_Seg_cancion);
					texto(frase1, frase2);
					copy_to_lcd();
					resetBuffer();
				
					GPIO_PinWrite(PORT_LED,PIN_LED1,0);
					GPIO_PinWrite(PORT_LED,PIN_LED2,1);
					GPIO_PinWrite(PORT_LED,PIN_LED3,0);
      }
    
		if(Modo == PROGRAMACION){
						resetBuffer();
						sprintf(frase1,"  HORA   T=%2.2f*C ", valorTemperatura);
						sprintf(frase2,"    %.2d:%.2d:%.2d  ",horas,minutos,segundos);
			  		texto(frase1, frase2);
				  	copy_to_lcd();
				  	resetBuffer();

						GPIO_PinWrite(PORT_LED,PIN_LED1,0);
						GPIO_PinWrite(PORT_LED,PIN_LED2,0);
						GPIO_PinWrite(PORT_LED,PIN_LED3,1);
		
			contador_Seg_cancion = 0;
			osTimerStop(tid_tiempoCancion);
				}
    
		}
  
		if(event.value.signals == senial_pulso_largo_CENTRE_PROG){
				osDelay(50);
			if(bloqueo_modo_reposo == 1 ){                            //Bloquea el sistema en REPOSO cuando no hay tarjeta SD
					Modo = REPOSO;
			}else{
					Modo = REPOSO;
			
					ledRGB_amarillo_on();
					osDelay(100);
					ledRGB_All_Off();
					osSignalSet(tid_Thread_LCD_Modo_segundos,senial_timer_representacion_LCD);
					osTimerStart(tid_SegundosReloj,1000);
			}
		}
    
		if(event.value.signals == senial_pulso_largo_CENTRE_REPRO){
				osDelay(50);
			if(bloqueo_modo_reposo == 1){                              //Bloquea el sistema en REPOSO cuando no hay tarjeta SD
					Modo = REPOSO;
			}else{
					Modo = PROGRAMACION;
			
					osTimerStop(tid_Parpadeo_LED_RGB);
					ledRGB_amarillo_on();
					osDelay(100);
					ledRGB_All_Off();
					osSignalSet(tid_Thread_LCD_Modo_segundos,senial_timer_representacion_LCD);
					osTimerStop(tid_SegundosReloj); 
					sleep_mode_UART3();
					osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
					enviar_UART3();
		   }
			}
    
			if(event.value.signals == senial_pulso_largo_CENTRE_REPOSO){
				osDelay(50);
				if(bloqueo_modo_reposo == 1){                           //Bloquea el sistema en REPOSO cuando no hay tarjeta SD
						Modo = REPOSO;
				}else{
						Modo = REPRODUCCION;
				
						ledRGB_amarillo_on();
						osDelay(100);
						ledRGB_All_Off();
						osSignalSet(tid_Thread_LCD_Modo_segundos,senial_timer_representacion_LCD);
						wake_up_mode_UART3();
						osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
						enviar_UART3();
				}
			}
  }
}

void Thread_recibe_UART3(void const *argument){
  while(1){
   recibir_UART3();
	 osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_recive);
  } 
}

void callbackSegundosReloj(void const*argument){
	osSignalSet(tid_Thread_Reloj,senial_SegundosReloj);
}

void Thread_Reloj (void const *argument) {
	osTimerStart(tid_SegundosReloj,1000);
	
	while(1){
		osSignalWait(senial_SegundosReloj, osWaitForever);
		if(segundos > 58){
			osDelay(1000);
			minutos++;
			segundos = 0;
			
				if (minutos > 59){
					minutos = 0;
					horas++;
			
					if(horas > 23){
							horas = 0;
					}
				}
		}else{
			osDelay(1000);
			segundos++;
		}
	}
}

void callback_tiempoCancion(void const *argument){
	
	contador_Seg_cancion++;
 tiempo_Min_cancion = contador_Seg_cancion/60;
 tiempo_Seg_cancion =contador_Seg_cancion-60*tiempo_Min_cancion;
}

/*
-01---001 suena
     -002 no suena
     -003 suena 
     -004 suena

-02---001 suena
     -002 suena
     -003 suena
     -004 imagine dragons

-03---001 countin stars
     -002 counting stars
     -003 campana con frecuencias variantes

-04---001 Babel
     -002 Castle of glass
     -003 I will wait
     -004 little lion man
     -005 No reason
     -006 Toxicity
     -007 The cave
     -008 Wake me up
     -009 Whisper in the dark
     -010 Working man
     -011 Hpato naruto
*/

void Thread_PULSACIONES_Modo_Repro_PROG(void const *argument){
		
			osEvent evt;
			int pauseplay = 0;
	    int var_aux_primera_cancion = 1;
			osTimerStop(tid_Parpadeo_LED_RGB);
      pause_music_UART3();
      enviar_UART3();
		
while(1){
		evt=osSignalWait(0,osWaitForever);
	
	if(Modo == REPRODUCCION){
				if(evt.value.signals == Pulsador_UP){
				
					      var_aux_primera_cancion = 0;
								carpeta++;
								contador_Seg_cancion = 0;
								osTimerStart(tid_tiempoCancion,1000);
								cargar_cancion_direccion(carpeta,cancion);
								osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
								enviar_UART3();

                osTimerStop(tid_Parpadeo_LED_RGB);					//Inician el parpadeo verde
								osTimerStart(tid_Parpadeo_LED_RGB,125);
								parpadeo_rgb_color = VERDE;
				}
        
				if(evt.value.signals == Pulsador_DOWN ){
					      var_aux_primera_cancion = 0;
								carpeta--;
								contador_Seg_cancion = 0;
								osTimerStart(tid_tiempoCancion,1000);
								if(carpeta <= 1){
										carpeta =1;
								}

								cargar_cancion_direccion(carpeta,cancion);              //Carga la canción y envía un mensaje para el TeraTerm
								osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
								enviar_UART3();
   
								osTimerStop(tid_Parpadeo_LED_RGB);        //Inician el parpadeo verde
								osTimerStart(tid_Parpadeo_LED_RGB,125);
								parpadeo_rgb_color = VERDE;
					}
        
					if(evt.value.signals == Pulsador_LEFT ){
							 var_aux_primera_cancion = 0;
								cancion--;
					      contador_Seg_cancion = 0;
								osTimerStart(tid_tiempoCancion,1000);
						
							if(cancion <= 1){
										cancion =1;
								}
								cargar_cancion_direccion(carpeta,cancion);
								osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
								enviar_UART3();

								osTimerStop(tid_Parpadeo_LED_RGB);          //Inician el parpadeo verde
								osTimerStart(tid_Parpadeo_LED_RGB,125);
								parpadeo_rgb_color = VERDE;
					}
          
					if(evt.value.signals == senial_pulso_corto_RIGHT){
						      	var_aux_primera_cancion = 0;
									cancion++;
									contador_Seg_cancion = 0;
									osTimerStart(tid_tiempoCancion,1000);
									cargar_cancion_direccion(carpeta,cancion);
									osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
									enviar_UART3();

                  osTimerStop(tid_Parpadeo_LED_RGB);						    //Inician el parpadeo verde
									osTimerStart(tid_Parpadeo_LED_RGB,125);
									parpadeo_rgb_color = VERDE;
					}
          
					if(evt.value.signals == senial_pulso_corto_CENTRE){
						 if(pauseplay == 0){
							    osTimerStop(tid_Parpadeo_LED_RGB);              //Inician el parpadeo azul
									osTimerStart(tid_Parpadeo_LED_RGB,500);
									parpadeo_rgb_color = AZUL;
							 
									osTimerStop(tid_tiempoCancion);
									pause_music_UART3();
									osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
									enviar_UART3();
									pauseplay = 1;
				      }else{
                
								  osTimerStop(tid_Parpadeo_LED_RGB);              //Inician el parpadeo verde
									osTimerStart(tid_Parpadeo_LED_RGB,125);
									parpadeo_rgb_color = VERDE;
								
									osTimerStart(tid_tiempoCancion,1000);
								if(var_aux_primera_cancion == 1){
									 contador_Seg_cancion = 0;
								   cargar_cancion_direccion(carpeta,cancion);
									 enviar_UART3();
									var_aux_primera_cancion = 0;
								}
									play_music_UART3 ();
									osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
									enviar_UART3();
									pauseplay = 0;
							}
					}
	
					if(evt.value.signals == senial_no_hay_cancion){
				
								carpeta = 1;
								cancion = 1;
						 var_aux_primera_cancion = 0;
								
								contador_Seg_cancion = 0;
								osTimerStart(tid_tiempoCancion,1000);

								cargar_cancion_direccion(carpeta,cancion);              //Carga la canción y envía un mensaje para el TeraTerm
								osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
								enviar_UART3();

                osTimerStop(tid_Parpadeo_LED_RGB);						          //Inician el parpadeo verde
								osTimerStart(tid_Parpadeo_LED_RGB,125);
								parpadeo_rgb_color = VERDE;
					}
          
					if(evt.value.signals == senial_acabo_cancion){
			
							osTimerStop(tid_tiempoCancion);
						 osTimerStop(tid_Parpadeo_LED_RGB);
						ledRGB_All_Off();
			      var_aux_primera_cancion = 1;
					}
	}
  
	if(Modo == PROGRAMACION){
					if(evt.value.signals == Pulsador_UP){
			
							osDelay(100);
      
								if(selectorHora == HORAS){
										if(horas == 23)
												horas = 0;
										else
												horas++;
								}
			
							if(selectorHora == MINUTOS){
										if(minutos == 59)
												minutos = 0;
										else
												minutos++;
							}
			
					if(selectorHora == SEGUNDOS){
						if(segundos == 59)
								segundos = 0;
						else
								segundos++;
					}
				
					}
					if(evt.value.signals == Pulsador_DOWN ){
	
						//ledRGB_rojo_on();
						osDelay(100);
			
							if(selectorHora == HORAS){
									if(horas == 0)
											horas = 23;
									else
											horas--;
					}
			
					if(selectorHora == MINUTOS){
						if(minutos == 0)
								minutos = 59;
						else
								minutos--;
					}
			
					if(selectorHora == SEGUNDOS){
							if(segundos == 0)
										segundos = 59;
								else
									segundos--;
							}
					}			
          
					if(evt.value.signals == Pulsador_LEFT ){
									osDelay(100);
      
						if(selectorHora == HORAS){
							selectorHora = SEGUNDOS;
						}
						else{
									if(selectorHora == MINUTOS){
											selectorHora = HORAS;
									}else{
											if(selectorHora == SEGUNDOS){
													selectorHora = MINUTOS;
											}
									}
						}	
					}
          
					if(evt.value.signals == Pulsador_RIGHT ){
			   	osDelay(100);
      
						if(selectorHora == HORAS){
								selectorHora = MINUTOS;
						}else{
								if(selectorHora == MINUTOS){
										selectorHora = SEGUNDOS;
								}else{
										if(selectorHora == SEGUNDOS){
												selectorHora = HORAS;
										}
								}
						}
					}
		}
		
		if(evt.value.signals == senial_sd_desconectada){
			
			      bloqueo_modo_reposo = 1;
		      	Modo = REPOSO;

			      osTimerStop(tid_Parpadeo_LED_RGB);                            //Inician el parpadeo rojo
				    osTimerStart(tid_Parpadeo_LED_RGB,100);
						parpadeo_rgb_color = ROJO;   

				   	osTimerStop(tid_tiempoCancion);
			      osSignalSet(tid_Thread_Zumbador,senial_sd_desconectada);
			            
			
				    osSignalWait(senial_sd_conectada,osWaitForever);
			      osSignalSet(tid_Thread_Zumbador,senial_sd_conectada);      
      			contador_Seg_cancion = 0;
			      osTimerStop(tid_Parpadeo_LED_RGB);
			      ledRGB_All_Off();
			      bloqueo_modo_reposo = 0;
		}
  }
}

void Thread_envio_UART0(void const* argument){
	osEvent event;
		
while(1){
	event = osSignalWait(0, osWaitForever);
			if(event.value.signals == senial_mostrar_comando_envia){
				funcionUART0ENVIOHORA(horas,minutos,segundos,1);
			}
      
			if(event.value.signals == senial_mostrar_comando_recive){
				funcionUART0ENVIOHORA(horas,minutos,segundos,0);
			}
  }
}

void callbackDuracion(void const *argument){
	osTimerStop(tid_DuracionPulsacion);
	
if(tipo_boton == BOTON_CENTRAL){
		osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_pulso_largo_CENTRE);
	//EL PULSO LARGO 
		if(Modo == PROGRAMACION) {
			osSignalSet(tid_Thread_LCD_Modo_segundos,senial_pulso_largo_CENTRE_PROG);
		}
		if(Modo == REPRODUCCION){
			osSignalSet(tid_Thread_LCD_Modo_segundos,senial_pulso_largo_CENTRE_REPRO);
		}
		if(Modo == REPOSO){
			osSignalSet(tid_Thread_LCD_Modo_segundos,senial_pulso_largo_CENTRE_REPOSO);
	}
flag_2seg_centre = 1;
}
if(tipo_boton == BOTON_RIGHT){
  osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_pulso_largo_RIGHT);
  flag_2seg_Right = 1;

}
  tipo_boton = BOTON_NINGUNO;
	osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
}


void Thread_Rebotes(void const *argument){
	
	osEvent evt;

	while(1){
		evt = osSignalWait(0,osWaitForever);
		if(evt.value.signals == Senial_Rise){
			
		osDelay(100);
	  LPC_GPIOINT -> IO0IntEnF |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);	//Pines a 1 para el flanco de bajada
			
		}
			if(evt.value.signals == Senial_Fall){
		  osDelay(100);
		  LPC_GPIOINT -> IO0IntEnR |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);	//Pines a 1 para el flanco de bajada
			
		}
			//caso de que se pulse unicamente el centro 
			if(evt.value.signals == senialRise_centre){
				  tipo_boton = BOTON_CENTRAL;
					flag_2seg_centre = 0;
					osTimerStart(tid_DuracionPulsacion,1000);
					osDelay(100);
				  LPC_GPIOINT -> IO0IntEnF |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);	//Pines a 1 para el flanco de bajada
		
			}
			if(evt.value.signals == senialFall_centre){
				 osTimerStop(tid_DuracionPulsacion);
					osDelay(100);
					LPC_GPIOINT -> IO0IntEnR |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);	//Pines a 1 para el flanco de bajada
					if(flag_2seg_centre == 0){
						 
							osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG, senial_pulso_corto_CENTRE);
						  osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
						}	
			}
			if(evt.value.signals == senial_Rise_Right){
			    tipo_boton = BOTON_RIGHT;
				flag_2seg_Right = 0;
				osTimerStart(tid_DuracionPulsacion,2000);
					osDelay(100);
				  LPC_GPIOINT -> IO0IntEnF |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);	//Pines a 1 para el flanco de bajada
		
			}
			if(evt.value.signals == senial_Fall_Right){
				osTimerStop(tid_DuracionPulsacion);
		    	osDelay(100);
					LPC_GPIOINT -> IO0IntEnR |=(1 << PIN_UP)|(1 << PIN_DOWN)|(1 << PIN_RIGHT)|(1 << PIN_LEFT)|(1 << PIN_CENTER);
			
				if(flag_2seg_Right == 0){
					osSignalSet(tid_Thread_PULSACIONES_Modo_Repro_PROG,senial_pulso_corto_RIGHT);
          osSignalSet(tid_Thread_Zumbador,senial_SIG_Zumbador);
				}
			}
	osThreadYield();
	}
}

void Thread_Zumbador (void const *argument) {
	osEvent evt;
  while (1) {
		evt=osSignalWait(0,osWaitForever);
			if(evt.value.signals == senial_SIG_Zumbador){		
					sonido();
	        osDelay(250);
        	pararSonido();
			}
			if(evt.value.signals == senial_sd_desconectada){
		      sonido_SD_desconectada();
			}
			if(evt.value.signals == senial_sd_conectada){
		      pararSonido();
			}
	}
}

void Thread_NivelVolumen (void const*argument) {
	int res = 0;
	int var_volumen_anterior = 0;
	LPC_SC->PCONP |= 1<<12;    //le damos voltage al adc
	LPC_ADC->ADCR |= 1<<21;    //REGISTRO DE CONTROL bit 21 es PDN el A/D pasa a estar operacional ESTO SOBRA
	LPC_ADC->ADCR =  ADCR_SETUP_SCM | SEL_AD0_1;//Configuracion de PINES AD0.0,clkdiv, PWRUP,
	
	GPIO_SetDir(PUERTO_POT,PIN_POT2,GPIO_DIR_INPUT);//en este pin se obtiene la entrada adc
	//configuracion de pin para contralar POT2
	PIN_Configure(PUERTO_POT,PIN_POT2,PIN_FUNC_3, PIN_PINMODE_PULLDOWN,PIN_PINMODE_NORMAL );
	
	while(1){
		osDelay(100);		
		LPC_ADC->ADCR |= START_CNV; //comienza una conversion ya 
		while((LPC_ADC->ADDR5 & ADC_DONE) == 0); //esperar a que termine la conversion
		
		res = (LPC_ADC->ADDR5>>4) & 0xFFF; //lee el dato de 12bit (mbed tutorial)
		volumen= res*15/2048; 
		
			if(var_volumen_anterior != volumen){//este if solo pretende que en caso de que el volumen sea el mismo que antes, no se envie el comando al mp3
					var_volumen_anterior = volumen;
					set_volumen(volumen);
				  osSignalSet(tid_Thread_envio_UART0,senial_mostrar_comando_envia);
					enviar_UART3();
			}			
	}	
}

void callback_Parpadeo_LED_RGB(void const* argument){
static uint8_t val = 1;
	if(parpadeo_rgb_color == VERDE && val == 1){ledRGB_verde_on();}
  if(parpadeo_rgb_color == AZUL && val == 1){ledRGB_azul_on();	}
	if(parpadeo_rgb_color == ROJO && val == 1){ledRGB_rojo_on();}
	if(val == 0){ledRGB_All_Off();}
val = !val;
}
