#include "GPIO_LPC17xx.h"
#include "PIN_LPC17xx.h"
#include "LPC17xx.h"

//------funciones de la UART USO DEL MP3
 void funcionUART0ENVIOHORA(int segundos,int minutos,int horas,int ReciveEnvia_comando);
 void subir_volumen(void);
 void bajar_volumen(void);
 void cargar_comando_segundaCancion_UART3(void);
 void cargar_cancion_direccion(uint8_t CARPETA, uint8_t cancion);
 void enviar_UART3(void);
 void recibir_UART3(void);
 void cargar_comando_primeraCancion_UART3(void);
 void wake_up_mode_UART3(void);
 void sleep_mode_UART3(void);
 void play_music_UART3(void);
 void reset_music_UART3(void);
 void pause_music_UART3(void);
 void set_volumen(uint8_t);
 void set_singleCycle(void);
