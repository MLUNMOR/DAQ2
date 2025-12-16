#ifndef ANALOG_H
#define ANALOG_H

//CONFIGURACIÓN Y EJERCICIO 1
int configura_se(int tarjeta);
int lee_analog(int tarjeta, int canal, unsigned short *valor);
int lectura_to_voltios(int lectura_digital, float *voltios);
int voltios_to_kelvin_lm335(float voltios, float *kelvin);

//SALIDAS, EJERCICIO 2
int kelvin_to_celsius(float kelvin, float *celsius);
int salida_analog_dig(int tarjeta, int canal, unsigned short digital);
int salida_analog_volts(int tarjeta, int canal, float volts, unsigned short max_dig);
int salida_analog_porcentaje(int tarjeta, int canal, unsigned short porcentaje, unsigned short max_dig);

//SENSOR DE DISTANCIA
int dame_cm(float volts, float *dist_cm);


#endif
