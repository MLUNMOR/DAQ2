#include <stdio.h>
#include <conio.h>
#include "../codigo_daq/cbw.h"
#include "analog.h"


int configura_se(int tarjeta) {
    int errorCode;
    errorCode = cbAInputMode(tarjeta, SINGLE_ENDED);
    return errorCode;
}

int lee_analog(int tarjeta, int canal, unsigned short *valor) {
    int errorCode;
    int rango = BIP10VOLTS;
    errorCode = cbAIn(tarjeta, canal, rango, valor);
    return errorCode;
}


int lectura_to_voltios(int lectura_digital, float *voltios) {
    const int max_adc = 4095;
    const float rango_voltios = 20.0f;
    *voltios = (((float)lectura_digital / max_adc) * rango_voltios) -10;
    return 0;
}


int voltios_to_kelvin_lm335(float vol, float *kelvin) {
    *kelvin = vol * 100.0f;
    return 0;
}

int kelvin_to_celsius(float kelvin, float *celsius) {
    *celsius = kelvin - 273.15f;
    return 0;
}

int salida_analog_dig(int tarjeta, int canal, unsigned short digital){
    int rango = BIP10VOLTS;
    int errorCode = cbAOut(tarjeta, canal, rango, digital);
    return errorCode;
}

int salida_analog_volts(int tarjeta, int canal, float volts, unsigned short max_dig){
    if(volts < 0) volts = 0;
    if(volts > 10) volts = 10;

    unsigned short dig = (unsigned short)((volts / 10) * max_dig);
    return salida_analog_dig(tarjeta, canal, dig);
}

int salida_analog_porcentaje(int tarjeta, int canal, unsigned short porcentaje, unsigned short max_dig){
    if(porcentaje > 100) porcentaje = 100;

    unsigned short dig = (unsigned short)(((float)porcentaje / 100.0f) * max_dig);
    return salida_analog_dig(tarjeta, canal, dig);
}

int dame_cm(float voltios, float *dist_cm){
    if(!dist_cm) return -1;

    // Puntos (1/cm ; V)
    float invd1 = 0.015f, V1 = 0.45f;
    float invd2 = 0.14f,  V2 = 3.00f;

    float m = (V2 - V1) / (invd2 - invd1);
    float c = V1 - m * invd1;

    float invd = (voltios - c) / m;
    if(invd <= 0){
        *dist_cm = 9999;
        return 0;
    }

    *dist_cm = 1.0f / invd;
    return 0;
}


