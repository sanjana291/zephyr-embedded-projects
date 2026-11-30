# SPI Master Loopback Test

## Description
Demonstrates SPI master communication using the **LPSPI3** peripheral. The application transmits an 8-byte test pattern at **100 kHz** and reads the received data. Transfers repeat every second.

## Hardware Connection
For loopback testing, connect the following pins on connector J9:

- **J9 pin 10 (LPSPI3 SDO)** → **J9 pin 3 (LPSPI3 SDI)**

This connects the SPI master data output to its data input so that transmitted data can be received back.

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
The UART console displays the received bytes. With the loopback connection in place, the received data should match the transmitted pattern:

```text
SPI Master Application
LPSPI3 ready
RX: 10 20 30 40 50 60 70 80
RX: 10 20 30 40 50 60 70 80
```

The output repeats approximately once per second.