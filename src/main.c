/* 
 * Copyright (c) 2025, Yamil Tolaba<yamiltolaba@gmail.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* === Headers files inclusions =============================================================== */

#include "shield.h"
#include "clock.h"
#include "chip.h"
#include "state.h"
#include <stdbool.h>
#include "cia.h" 

/* === Private function declarations =========================================================== */

/**
 * @brief Función de prender la alarma
 *
 */
void TurnOnAlarm(void);

/**
 * @brief Función de apagar la alarma
 *
 */
void TurnOffAlarm(void);
static void ConfigureSystick(void);

/* === Public variable definitions ============================================================= */

//! Estado actual del reloj
states_e current_state = invalid_time;

/* === Private variable definitions ============================================================ */

static struct shield_s * shield;

static clock_p clock;

static volatile uint32_t ticks = 0;
//static volatile uint32_t ticks2 = 0;

/* === Private function implementation ========================================================= */

static void ConfigureSystick(void) {
    SystemCoreClockUpdate();
    SysTick_Config(SystemCoreClock / 1000);    
}

void TurnOnAlarm(void) {
    DigitalOutputDeactivate(shield->buzzer); 
}

void TurnOffAlarm(void) {
    DigitalOutputActivate(shield->buzzer);
}
// static bool blink_state = false;
// static uint32_t last_blink = 0;


/* === Public function implementation ========================================================= */

int main(void) {

    uint32_t debounce = 0;
    shield = ShieldCreate();
    DigitalOutputActivate(shield->buzzer);

    check_button_hold_p set_time = &(struct check_button_hold_s){
        .button = shield->set_time,
        .counter = 0,
        .time_to_hold = TIME_TO_HOLD_TO_CHANGE_STATE_MS,
    };
    clock_alarm_driver_p alarm_driver = &(struct clock_alarm_driver_s){
        .TurnOnAlarm = TurnOnAlarm,
        .TurnOffAlarm = TurnOffAlarm,
    };
    check_button_hold_p set_alarm = &(struct check_button_hold_s){
        .button = shield->set_alarm,
        .counter = 0,
        .time_to_hold = TIME_TO_HOLD_TO_CHANGE_STATE_MS,
    };
    

    clock = ClockCreate(1000, alarm_driver, 500);
    ConfigureSystick();
    ChangeState(shield, clock, invalid_time);

    // Configurar LED3 (verde) Test
    Chip_SCU_PinMuxSet(LED_3_PORT, LED_3_PIN, SCU_MODE_INBUFF_EN | SCU_MODE_INACT | LED_3_FUNC);
    Chip_GPIO_SetPinDIR(LPC_GPIO_PORT, LED_3_GPIO, LED_3_BIT, true);         // Salida
    Chip_GPIO_SetPinState(LPC_GPIO_PORT, LED_3_GPIO, LED_3_BIT, false);      // Apagado


    while (1) {
        if ((ticks - debounce) == 20) {
            debounce = ticks;
            State(shield, clock, set_time, set_alarm);
        }
    }
}

void SysTick_Handler(void) {
    clock_time_u current_time;
    ClockNewTick(clock);    
    DisplayRefresh(shield->display);
    //ticks2++;


    if (current_state == valid_time || current_state == invalid_time) {
        ClockGetTime(clock, &current_time);
        DisplayWriteBCD(shield->display, &current_time.bcd[2], sizeof(current_time.bcd));           

    }

    
    
    if (current_state == invalid_time) {
        DigitalOutputActivate(shield->buzzer);   
    } else {
        DigitalOutputDeactivate(shield->buzzer); // Apagar buzzer
    }
    
    if (current_state == invalid_time) {
        DigitalOutputActivate(shield->buzzer);  // shield->red
        Chip_GPIO_SetPinState(LPC_GPIO_PORT, LED_3_GPIO, LED_3_BIT, true);  // Enciende LED3
    } else {
        DigitalOutputDeactivate(shield->buzzer);
        Chip_GPIO_SetPinState(LPC_GPIO_PORT, LED_3_GPIO, LED_3_BIT, false); // Apaga LED3
    }

    ticks++;
}




/* === End of documentation ==================================================================== */

/** @} End of module definition for doxygen */
