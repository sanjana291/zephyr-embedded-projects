
# Camera and Display Sample

## Description
Captures video frames from the camera and displays them on the LCD. The application reports video capabilities, active format, frame size, and timestamp.

## Hardware Connections
- **J11:** Connect the MIPI DSI display.
- **J14:** Connect the MIPI CSI camera.
- Ensure the camera and display are properly connected before powering on the board.

## UART Configuration
- Connect the J4 debug connector to the MCU-Link Debug Probe UART interface.
- Open Tera Term on the PC and select the appropriate serial port.
- Set the baud rate to **115200**.

## Configuration
- Camera interface: MIPI CSI
- Display interface: MIPI DSI
- Video format: XRGB32
- Requested resolution: 640 × 480
- LCD resolution: 480 × 800

## Build
```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .
```

## Expected Output
```text
Video device: ...
- Active format: ... 640x480 pitch 2560
Capture started
Got frame 0! size: ...; timestamp ... ms
```

*Note: Actual video format, frame size, and timestamps depend on the camera pipeline and driver configuration.*
