#ifndef _GREY_H
#define _GREY_H

#include "ti_msp_dl_config.h"
#include "Board.h"

#define P1          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P1_PIN)
#define P2          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P2_PIN)
#define P3          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P3_PIN)
#define P4          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P4_PIN)
#define P5          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P5_PIN)
#define P6          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P6_PIN)
#define P7          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P7_PIN)
#define P8          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P8_PIN)
#define P9          DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P9_PIN)
#define P10         DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P10_PIN)
#define P11         DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P11_PIN)
#define P12         DL_GPIO_readPins(Grey_Sensor_PORT,Grey_Sensor_P12_PIN)

int Center(void);
void Grey_Control(int32_t BaseSpeed);


#endif  /* _GREY_H */

