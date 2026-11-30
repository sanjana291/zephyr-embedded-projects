
# ADC Sample

## Description
Reads the ADC value from LPADC0 CH2 and displays the raw ADC value and voltage in millivolts every second.

## Hardware Connection
- Connect a 0–1.8 V input signal to **J9 pin 23 (LPADC0 CH2)**.
- Ensure the input voltage stays within the specified range.

## UART Configuration
- Connect the J4 debug connector to the MCU-Link Debug Probe UART interface.
- Open Tera Term on the PC and select the appropriate serial port.
- Set the baud rate to **115200**.

## Build
```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .
```

## Expected Output
```text
ADC Test Application Started
Raw ADC value: 2048 | Voltage: 900 mV
Raw ADC value: 2100 | Voltage: 923 mV
```

*Note: Output values are examples; actual readings depend on the input voltage and ADC configuration.*
