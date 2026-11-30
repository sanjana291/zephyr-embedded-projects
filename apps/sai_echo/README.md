# I2S Audio Passthrough Sample

## Description
Demonstrates real-time audio passthrough using the **TLV320AIC3106 audio codec** and **SAI1 I2S interface**. The application captures stereo audio at **16 kHz, 16-bit** resolution and routes the captured audio to the codec output.

The application initializes the codec, starts I2S receive and transmit, and unmutes the output after the initial settling period.

## Hardware Connection
- **J17:** Connect an audio source to the input audio jack.
- **J18:** Connect a microphone to the microphone jack.
- **J15:** Connect headphones or an audio output device to the audio output jack.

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
The UART console displays:

```text
I2S audio passthrough test
I2S audio passthrough started
```

Audio captured from the selected input is routed to the audio output. If using the microphone input, speak into the microphone and check the output device connected to J15.
