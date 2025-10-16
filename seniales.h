
//señales de uart

#define senial_evento_UART0            0x01
#define senial_uart0_RECEIVE_COMPLETE  0x02
#define senial_uart0_TRANSFER_COMPLETE 0x03
#define senial_uart0_SEND_COMPLETE    0x04
#define senial_uart0_TX_COMPLETE      0x05


#define senial_evento_UART3            0x06
#define senial_uart3_RECEIVE_COMPLETE  0x07
#define senial_uart3_TRANSFER_COMPLETE 0x08
#define senial_uart3_SEND_COMPLETE    0x09
#define senial_uart3_TX_COMPLETE      0x10

//------proyecto pulsadores definiciones--------

#define Senial_Rise     0x11
#define Senial_Fall     0x12

#define PUERTO_INT 			0

#define PIN_DOWN  17 // PIN 12
#define PIN_LEFT  15 // PIN 13
#define PIN_UP    23 // PIN 15
#define PIN_RIGHT 24 // PIN 16 
#define PIN_CENTER 16 //PIN 14

//señales de pulsaciones
#define Pulsador_UP    		17		//Señales de los pulsadores
#define Pulsador_DOWN  		18
#define Pulsador_LEFT  		19
#define Pulsador_RIGHT  	20
#define Pulsador_CENTER  	21

//señals de duracion pulsacion 
#define Senial_DuracionPulsacion 0x22
#define senialRise_centre    0x23
#define senialFall_centre    0x24 
#define senial_pulso_largo_CENTRE 0x25
#define senial_pulso_corto_CENTRE 0x26

//señales de gestion de led1led2led3led4
#define PIN_LED1 18
#define PIN_LED2 20
#define PIN_LED3 21
#define PIN_LED4 23

#define PORT_LED 1
//señales falta de tarjeta error

#define senial_sd_desconectada 0x27
#define senial_sd_conectada    0x28

#define senial_no_hay_cancion 0x29
#define senial_timer_representacion_LCD 0x30

#define senial_pulso_largo_CENTRE_PROG 0x31
#define senial_pulso_largo_CENTRE_REPRO 0x32
#define senial_pulso_largo_CENTRE_REPOSO 0x33

#define senial_SegundosReloj  0x33

#define senial_SIG_Zumbador  0x34

#define senial_acabo_cancion  0x35

#define senial_mostrar_comando_recive 0x36
#define senial_mostrar_comando_envia 0x37

#define senial_pause_mp3 0x38
#define senial_play_mp3 0x39

#define senial_Rise_Right 0x40
#define senial_Fall_Right 0x41 

#define senial_pulso_corto_RIGHT 0x42
#define senial_pulso_largo_RIGHT 0x43
