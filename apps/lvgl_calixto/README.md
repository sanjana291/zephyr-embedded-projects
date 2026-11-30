
# LVGL Display Sample

## Description
Displays the Calixto logo on the i.MX RT1176 LCD using LVGL at a resolution of **480 × 800**.

## Hardware Connection
- Connect the display to the **J11 MIPI DSI connector**.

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
The Calixto logo is displayed on the LCD at **480 × 800** resolution.
