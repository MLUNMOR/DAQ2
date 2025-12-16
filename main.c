
#include <stdio.h>
#include <stdlib.h>
// #include <conio.h>     // opcional, solo si lo usas
// #include <unistd.h>    // opcional, solo si lo usas

/******** ATENCIÓN, es posible que tengas que corregir la ruta a inidaq.h ***********/
#include "inidaq.h"
#include "analog.h"

int main(void){
    int numdaqs = 0;
    int err = 0;


    int tarjeta = 0;
    int canal = 0;
    unsigned short lectura;
    float voltios, kelvin, celsius, dist;
    int error;


    DaqDeviceDescriptor listadaqs[MAXNUMDAQS];

    if (inidaq(&numdaqs, listadaqs) != 0) {
        return -1;
    }   /* Si hay una tarjeta, su número es siempre 0 */
    tarjeta = 0;
    /***** INSERTA AQUI TU CODIGO *****/

    // Configurar modo single-ended
    error = configura_se(tarjeta);
    if (error != 0) {
        printf("Error al configurar: %d\n", error);
        return 1;
    }

    // Leer valor digital
    error = lee_analog(tarjeta, canal, &lectura);
    if (error != 0) {
        printf("Error al leer: %d\n", error);
        return 1;
    }

    while(1){
        error = lee_analog(tarjeta, canal, &lectura);

        // ---------------------------
        // SENSOR LM335 (canal 0)
        // ---------------------------

        // Convertir a voltios
        lectura_to_voltios(lectura, &voltios);

        // Convertir a Kelvin
        voltios_to_kelvin_lm335(voltios, &kelvin);

        // Convertir a Celsius
        kelvin_to_celsius(kelvin, &celsius);

        //printf("Lectura digital: %u ", lectura);
        //printf("Voltios: %.3f V ", voltios);
        //printf("Temperatura: %.2f °C\n", celsius);


        // ---------------------------
        // SALIDA ANALÓGICA (canal 1)
        // ---------------------------

        static int porcentaje = 0;
        salida_analog_porcentaje(tarjeta, 0, porcentaje, 4095);
        salida_analog_porcentaje(tarjeta, 1, porcentaje, 4095);

        porcentaje += 10;
        if(porcentaje > 100) porcentaje = 0;

        SleepEx(500, FALSE);
        printf("\n");

         // ---------------------------
        // SENSOR DISTANCIA (canal 4)
        // ---------------------------
        err = lee_analog(tarjeta, 4, &lectura);
        if(err){
            printf("Error leyendo sensor distancia: %d\n", err);
            break;
        }

        lectura_to_voltios(lectura, &voltios);
        dame_cm(voltios, &dist);

        printf("Distancia -> Dig: %u  Volt: %.3f V  Dist: %.2f cm\n",
               lectura, voltios, dist);


    }




    /***** INSERTA ANTES TU CODIGO. cbReleaseDaqDevice desconecta la tarjeta *****/
    err = cbReleaseDaqDevice(0);
    return err;
}
