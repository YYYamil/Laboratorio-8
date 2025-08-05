/*********************************************************************************************************************
Copyright (c) 2025, Yamil Tolaba<yamiltolaba@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*********************************************************************************************************************/

/** @file digital.c
 ** @brief Codigo fuente del modulo para la gestion de entradas y salidas digitales.
**/
/* === Headers files inclusions ==================================================================================== */

#include "digital.h"
#include "config.h"
#include "chip.h"
#include <stdlib.h>
 
 /** ===================== ENTRADAS DIGITALES ===================== */
 
 #ifndef DIGITAL_INPUT_MAX_INSTANCE
 #define DIGITAL_INPUT_MAX_INSTANCE 4
 #endif
 
 struct digital_input_s {
     uint8_t port;
     uint32_t pin;
     bool inverted;
     bool laststate;
 #ifndef USE_DYNAMIC_MEMORY
     bool used;
 #endif
 };
 
 #ifndef USE_DYNAMIC_MEMORY
 static struct digital_input_s input_instances[DIGITAL_INPUT_MAX_INSTANCE] = {0};
 #endif
 
 #ifndef USE_DYNAMIC_MEMORY
 static digital_input_p CreateInputInstance(void) {
     for (int i = 0; i < DIGITAL_INPUT_MAX_INSTANCE; i++) {
         if (!input_instances[i].used) {
             input_instances[i].used = true;
             return &input_instances[i];
         }
     }
     return NULL;
 }
 #endif
 
 digital_input_p DigitalInputCreate(uint8_t port, uint32_t pin, bool inverted) {
 #ifdef USE_DYNAMIC_MEMORY
     digital_input_p self = malloc(sizeof(struct digital_input_s));
 #else
     digital_input_p self = CreateInputInstance();
 #endif
     if (self) {
         self->port = port;
         self->pin = pin;
         self->inverted = inverted;
         Chip_GPIO_SetPinDIR(LPC_GPIO_PORT, self->port, self->pin, false);
         self->laststate = DigitalInputGetIsActive(self);
     }
     return self;
 }
 
 bool DigitalInputGetIsActive(digital_input_p self) {
     bool state = Chip_GPIO_ReadPortBit(LPC_GPIO_PORT, self->port, self->pin);
     return self->inverted ? !state : state;
 }
 
 digital_input_changes_t DigitalInputWasChanged(digital_input_p self) {
     bool current = DigitalInputGetIsActive(self);
     digital_input_changes_t result = DIGITAL_INPUT_NO_CHANGE;
     if (!self->laststate && current) result = DIGITAL_INPUT_WAS_ACTIVATED;
     else if (self->laststate && !current) result = DIGITAL_INPUT_WAS_DEACTIVATED;
     self->laststate = current;
     return result;
 }
 
 bool DigitalInputWasActivated(digital_input_p self) {
     return DigitalInputWasChanged(self) == DIGITAL_INPUT_WAS_ACTIVATED;
 }
 
 bool DigitalInputWasDeactivated(digital_input_p self) {
     return DigitalInputWasChanged(self) == DIGITAL_INPUT_WAS_DEACTIVATED;
 }
 
 /** ===================== SALIDAS DIGITALES ====================== */
 
 #ifndef DIGITAL_OUTPUT_MAX_INSTANCE
 #define DIGITAL_OUTPUT_MAX_INSTANCE 4
 #endif
 
 struct digital_output_s {
     uint8_t port;
     uint32_t pin;
 #ifndef USE_DYNAMIC_MEMORY
     bool used;
 #endif
 };
 
 #ifndef USE_DYNAMIC_MEMORY
 static struct digital_output_s output_instances[DIGITAL_OUTPUT_MAX_INSTANCE] = {0};
 #endif
 
 #ifndef USE_DYNAMIC_MEMORY
 static digital_output_p CreateOutputInstance(void) {
     for (int i = 0; i < DIGITAL_OUTPUT_MAX_INSTANCE; i++) {
         if (!output_instances[i].used) {
             output_instances[i].used = true;
             return &output_instances[i];
         }
     }
     return NULL;
 }
 #endif
 
 digital_output_p DigitalOutputCreate(uint8_t port, uint32_t pin) {
 #ifdef USE_DYNAMIC_MEMORY
     digital_output_p self = malloc(sizeof(struct digital_output_s));
 #else
     digital_output_p self = CreateOutputInstance();
 #endif
     if (self) {
         self->port = port;
         self->pin = pin;
         Chip_GPIO_SetPinState(LPC_GPIO_PORT, self->port, self->pin, false);
         Chip_GPIO_SetPinDIR(LPC_GPIO_PORT, self->port, self->pin, true);
     }
     return self;
 }
 
 void DigitalOutputActivate(digital_output_p self) {
     Chip_GPIO_SetPinState(LPC_GPIO_PORT, self->port, self->pin, true);
 }
 
 void DigitalOutputDeactivate(digital_output_p self) {
     Chip_GPIO_SetPinState(LPC_GPIO_PORT, self->port, self->pin, false);
 }
 
 void DigitalOutputToggle(digital_output_p self) {
     Chip_GPIO_SetPinToggle(LPC_GPIO_PORT, self->port, self->pin);
 }
 /* === End of documentation ======================================================================================== */
