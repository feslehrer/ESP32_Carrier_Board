#ifndef NUNCHUK_H
#define NUNCHUK_H

#include <stdint.h>

/* Indizes im Datenarray */
enum {
    NUNCHUK_JOY_X = 0,   /* 0..255, Mitte ca. 128 */
    NUNCHUK_JOY_Y,       /* 0..255, Mitte ca. 128 */
    NUNCHUK_ACC_X,       /* 0..1023 */
    NUNCHUK_ACC_Y,       /* 0..1023 */
    NUNCHUK_ACC_Z,       /* 0..1023 */
    NUNCHUK_BUTTONS      /* Bit 0 = Z, Bit 1 = C, 1 = gedrueckt */
};

#define NUNCHUK_BUTTON_Z  0x01
#define NUNCHUK_BUTTON_C  0x02

void nunchuk_init(void);                /* einmal beim Start aufrufen */
void nunchuk_read(uint16_t *ndata);     /* ndata: Array mit 6 Elementen */

#endif