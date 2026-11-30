# LPUART8 Polling UART Test

## Description
Demonstrates UART communication using the **LPUART8** peripheral with polling-based reception and transmission. The application prints a startup message, continuously checks for incoming characters, and echoes each received character back to the sender.

## Hardware Connection
LPUART8 is available on connector J9:

- **J9 pin 21:** UART RX
- **J9 pin 22:** UART TX

For testing with an external USB-to-UART adapter, connect:
- Board RX (J9 pin 21) to adapter TX.
- Board TX (J9 pin 22) to adapter RX.
- Board GND to adapter GND.

Use a compatible UART logic voltage level.

## UART Connection
- Connect the external USB-to-UART adapter to the J9 UART pins.
- Open Tera Term on the PC and select the adapter's serial port.
- Set the baud rate to match the LPUART8 configuration in the devicetree or application.

## Build
```bash id="v9jz13"
west build -b imxrt1176_som/mimxrt1176/cm7 .
```

## Expected Result
The external serial terminal displays:

```text id="r1f9cb"
UART POLLING TEST
Type characters to test UART RX and TX.
```

When you type characters in the terminal, the board echoes them back through LPUART8.