#ifndef DIGITAL_H_INCLUDED
#define DIGITAL_H_INCLUDED

#include "cbw.h"

int read5switch(int tarjeta, unsigned short *data);
int enciende_5_leds_A(int tarjeta, unsigned short salidas);
int blink_leds(int tarjeta);
int enciende_5_leds_A (int tarjeta, unsigned short salidas);
int lee_una_entrada_digital (int tarjeta, int puerto, int canal, unsigned short *valor);

#endif

