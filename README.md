# LPC1768 Blind Assistive Communication Firmware

Keil µVision 5 Embedded C starter implementation for the project described in the supplied guide. It reads four tactile buttons, gives buzzer/LED feedback, sends requests through UART1 to an HC-05, and accepts caregiver `ACK`, `DONE`, and `STATUS` lines.

## Source files

- `src/main.c` - initialization, main loop, pending-request state, and UART line handling.
- `src/buttons.c` - active-low button inputs, 30 ms debounce, and a 2 second emergency hold.
- `src/uart1.c` - UART1 at 9600 baud, 8-N-1, with P0.15 TXD1 and P0.16 RXD1.
- `src/requests.c` - request names and IDs from 01 through 99.
- `src/protocol.c` - strict parsing of `ACK,nn`, `DONE,nn`, and `STATUS`.
- `src/feedback.c` - configurable LED states and buzzer patterns.
- `src/config.h` - board-specific pin and timing settings.

## Keil setup

Create or open an LPC1768 project and add all `.c` files under `src/` to the target. The project must provide the NXP/CMSIS `LPC17xx.h` and startup code. Set `CPU_CLOCK_HZ` in `src/config.h` to match the CPU clock configured in µVision. The UART divisor uses this value because UART1 peripheral clock is configured to CCLK.

Before compiling for hardware, confirm the selected compiler's C library supports `sprintf`, and confirm its device header exposes the CMSIS register names used here. Change `src/config.h` to match your actual board wiring. This source assumes the mbed LPC1768 LED pins P1.18, P1.20, and P1.21; an external active buzzer on P2.4; and four external normally-open buttons on P2.0-P2.3 wired to ground. Buttons use internal pull-ups. Never connect a 5 V signal to an LPC1768 GPIO pin.

For UART, cross the data lines: HC-05 TXD to LPC P0.16/RXD1 and HC-05 RXD to LPC P0.15/TXD1. Join grounds. Check the exact HC-05 breakout supply and logic-level requirements before powering it.

## Bluetooth text protocol

The LPC1768 sends one newline-terminated line per request:

```text
REQ,01,WATER
REQ,02,FOOD
REQ,03,ASSISTANCE
REQ,04,EMERGENCY
```

The caregiver terminal can send `ACK,01` to acknowledge, `DONE,01` to complete, or `STATUS` to query the current request. Replies include `STATE,01,ACKNOWLEDGED`, `STATE,01,COMPLETED`, or `STATE,01,WAITING_FOR_ACK`. Only one request can be pending at a time; additional button presses indicate an error until completion or timeout. The emergency request fires after holding its dedicated button for two seconds.

The guide describes a supervised academic prototype. This firmware does not detect medical conditions, contact emergency services, guarantee Bluetooth delivery, or replace an independent way to request urgent help.
