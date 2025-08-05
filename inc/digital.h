/** @file digital.h
 ** @brief Declaraciones del modulo para la gestion de entrada y salidas digitales
 ** puedo agregar explicacion extra a mi archivo

 **/

 #ifndef DIGITAL_H_
 #define DIGITAL_H_
 
 #include <stdint.h>
 #include <stdbool.h>
 
 #ifdef __cplusplus
 extern "C" {
 #endif
 /* === Public data type declarations =============================================================================== */

 typedef enum digital_input_changes_e {
    DIGITAL_INPUT_WAS_ACTIVATED = 1,
    DIGITAL_INPUT_NO_CHANGE = 0,
    DIGITAL_INPUT_WAS_DEACTIVATED = -1,
} digital_input_changes_t;

 
 /** ========================== SALIDAS DIGITALES =========================== */
 
 typedef struct digital_output_s * digital_output_p;
 
 digital_output_p DigitalOutputCreate(uint8_t port, uint32_t pin);
 void DigitalOutputActivate(digital_output_p self);
 void DigitalOutputDeactivate(digital_output_p self);
 void DigitalOutputToggle(digital_output_p self);
 
 //************* teoria 14-5 AGREGAMOS LAS ENTRADAS

 /** ========================== ENTRADAS DIGITALES ========================== */
 
 typedef struct digital_input_s * digital_input_p;
 
 digital_input_p DigitalInputCreate(uint8_t port, uint32_t pin, bool inverted);
 bool DigitalInputGetIsActive(digital_input_p input);
 bool DigitalInputWasActivated(digital_input_p input);
 bool DigitalInputWasDeactivated(digital_input_p input);
 digital_input_changes_t DigitalInputWasChanged(digital_input_p input);
 #ifdef __cplusplus
 }
 #endif
 
 #endif /* DIGITAL_H_ */
 