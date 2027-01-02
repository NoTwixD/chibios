/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

#ifndef PORTAB_H
#define PORTAB_H

/* The board has no LED, PA5 is a spare pad.*/
#define PORTAB_LINE_LED1                    PAL_LINE(GPIOA, 5U)
#define PORTAB_LED_OFF                      PAL_HIGH
#define PORTAB_LED_ON                       PAL_LOW

/* SCL is PC16 and SDA is PC17, which are also the USB pads. The pads
   without a remap, PA10 and PA11, are not available on the F8U6 package.*/
#define PORTAB_I2C1                         I2CD1

#ifdef __cplusplus
extern "C" {
#endif
  extern const hal_i2c_config_t portab_i2ccfg;
  void portab_setup(void);
#ifdef __cplusplus
}
#endif

#endif /* PORTAB_H */
