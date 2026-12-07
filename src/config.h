#ifndef CONFIG_H
#define CONFIG_H
#include <stdint.h>

/* Match this value to the CPU clock configured in the Keil project. */
#ifndef CPU_CLOCK_HZ
#define CPU_CLOCK_HZ            100000000u
#endif

/* Hardware defaults for the LPC1768 + external HC-05 prototype.
 * Change these macros to match your board and wiring before building.
 */
#define BUTTON_PORT             2u
#define BUTTON_WATER_PIN        0u
#define BUTTON_FOOD_PIN         1u
#define BUTTON_ASSIST_PIN       2u
#define BUTTON_EMERGENCY_PIN    3u

/* Buttons are wired between the pin and GND; internal pull-ups are enabled. */
#define LED_PORT                1u
#define LED_SEND_PIN            18u
#define LED_ACK_PIN             20u
#define LED_ERROR_PIN           21u
#define BUZZER_PORT             2u
#define BUZZER_PIN              4u  /* External active buzzer recommended. */

#define UART1_BAUD              9600u
#define DEBOUNCE_MS             30u
#define EMERGENCY_HOLD_MS       2000u
#define REQUEST_TIMEOUT_MS      30000u

#endif
