# RS-485 Communication Sample

## Description
Demonstrates RS-485 communication using the Calixto board. The application configures the UART for **9600 baud, 8 data bits, no parity, and 1 stop bit (9600 8-N-1)**. It transmits a message every two seconds and uses an interrupt-driven callback to receive and print incoming data.

## Hardware Connection
- Connect the RS-485 interface through the **J8 connector**.
- Connect the board to a compatible RS-485 device using the differential **A and B** lines.
- Ensure both devices use compatible UART settings and appropriate bus termination where required.

## UART Connection
- Connect J4 debug connector to the MCU-Link Debug Probe UART interface.
- Open Tera Term on the PC.
- Select the appropriate serial port.
- Set the baud rate to **115200**.

## Build
```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .
```

## Expected Result
The UART debug console displays:
```text
RS-485 devices ready
```

The application repeatedly transmits:
```text
Hello RS-485 from Calixto!
```

When data is received through the RS-485 interface, the received characters are printed:
```text
RX data: Received message
```
