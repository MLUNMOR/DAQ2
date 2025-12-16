#include <conio.h>
#include <windows.h>
#include "digital.h"
#include <stdio.h>

int read5switch(int tarjeta, unsigned short *data){
    int err = 0;
    err = cbDIn(tarjeta, FIRSTPORTB, data);
    if(err != 0){
        return err;
    }

    *data &= 0x1F;

    return 0;
}

int enciende_5_leds_A(int tarjeta, unsigned short salidas)
{
    int err;
    unsigned short leds = salidas & 0x1F;
    err = cbDOut(tarjeta, FIRSTPORTA, leds);
    return err;
}

int blink_leds(int tarjeta)
{
    int err = 0;
    unsigned short estado = 0x1F;

    if (kbhit()) getch();

    while (!kbhit() && !err)
    {
        err = cbDOut(tarjeta, FIRSTPORTA, estado);
        if (err) return err;

        estado ^= 0x1F;
        SleepEx(300,FALSE);
    }

    if (kbhit()) getch();

    return err;
}

int lee_una_entrada_digital(int tarjeta, int puerto, int canal, unsigned short *valor) {
    int err;
    unsigned short puerto_valor;

    // Leer todo el puerto
    err = cbDIn(tarjeta, puerto, &puerto_valor);
    if (err != 0) {
        return err;
    }

    // Extraer el bit correspondiente
    *valor = (puerto_valor >> canal) & 1u;

    return 0;
}

int lee_final_carrera(int tarjeta, unsigned short *estado) {
    int err = lee_una_entrada_digital(tarjeta, FIRSTPORTB, 6, estado);
    if (!err) {
        if (*estado == 0) {
            printf("Presionado\n");
        } else {
            printf("Liberado\n");
        }
    }
    return err;
}
