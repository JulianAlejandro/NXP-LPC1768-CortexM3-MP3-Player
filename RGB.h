
//Definición de las constantes del programa para modificar los registros
#define port_rgb       2
#define R          3 		//P2_1 //DIP 23  //Azul
#define G          2 		//P2_2 //DIP 24  //Verde
#define B          1 		//P2_3 //DIP 25  //Rojo

extern void ledRGB_azul_on(void);
extern void ledRGB_morado_on(void);
extern void ledRGB_verde_on(void);
extern void ledRGB_rojo_on(void);
extern void ledRGB_amarillo_on(void);
extern void ledRGB_All_Off(void);
extern void Init_rgb(void);
