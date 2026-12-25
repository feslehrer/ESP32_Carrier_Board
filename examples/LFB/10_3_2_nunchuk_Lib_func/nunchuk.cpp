/* Nintendo Nunchuk ueber I2C (Arduino, Wire-Bibliothek) */
#include <Arduino.h>
#include <Wire.h>
#include "nunchuk.h"

static const uint8_t NUNCHUK_ADDR = 0x52;   /* 7-Bit-Adresse */

/* Schreibt len Bytes an den Nunchuk. Rueckgabe: true = OK */
static bool nunchuk_write(const uint8_t *data, uint8_t len)
{
    Wire.beginTransmission(NUNCHUK_ADDR);
    Wire.write(data, len);
    return Wire.endTransmission() == 0;
}

void nunchuk_init(void)
{
    Wire.begin();
#if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000, true);       /* verhindert Haengenbleiben */
#endif
    delay(100);

    /* Initialisierung ohne Verschluesselung */
    const uint8_t init1[] = { 0xF0, 0x55 };
    const uint8_t init2[] = { 0xFB, 0x00 };

    nunchuk_write(init1, sizeof init1);
    delay(1);
    nunchuk_write(init2, sizeof init2);
    delay(1);
}

/* Bei einem I2C-Fehler bleibt ndata unveraendert. */
void nunchuk_read(uint16_t *ndata)
{
    const uint8_t reg = 0x00;
    uint8_t raw[6];

    /* Messwerte anfordern */
    if (!nunchuk_write(&reg, 1))
        return;
    delay(1);                               /* Zeit zum Wandeln */

    if (Wire.requestFrom(NUNCHUK_ADDR, (uint8_t)sizeof raw) != sizeof raw)
        return;

    for (uint8_t i = 0; i < sizeof raw; i++)
        raw[i] = Wire.read();

    /* Joystick: 8 Bit */
    ndata[NUNCHUK_JOY_X] = raw[0];
    ndata[NUNCHUK_JOY_Y] = raw[1];

    /* Beschleunigung: 10 Bit, die unteren 2 Bit stecken in raw[5] */
    ndata[NUNCHUK_ACC_X] = ((uint16_t)raw[2] << 2) | ((raw[5] >> 2) & 0x03);
    ndata[NUNCHUK_ACC_Y] = ((uint16_t)raw[3] << 2) | ((raw[5] >> 4) & 0x03);
    ndata[NUNCHUK_ACC_Z] = ((uint16_t)raw[4] << 2) | ((raw[5] >> 6) & 0x03);

    /* Tasten sind low-aktiv, daher invertieren */
    ndata[NUNCHUK_BUTTONS] = (uint8_t)~raw[5] & 0x03;
}