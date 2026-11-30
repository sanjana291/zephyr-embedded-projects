# SD Card Filesystem Sample

## Description
Demonstrates SD card storage access using the Zephyr disk access and filesystem APIs. The application initializes the storage device, reads sector information, mounts the filesystem, unmounts and remounts it, and lists the contents of the root directory.

If `CONFIG_FS_SAMPLE_CREATE_SOME_ENTRIES` is enabled, it also creates a test file named `some_test.txt` and a directory named `calixto_test_dir`.

## Hardware Connection
- Insert a compatible SD card into the **J6 SD card connector**.
- The application uses the board's USDHC2 interface to access the SD card.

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
When the SD card is detected and the filesystem mounts successfully, the console displays storage information and the directory contents, for example:

```text
Disk mounted.

Listing dir /SD: ...
[FILE] some_test.txt (size = 0)
[DIR ] calixto_test_dir
```

The listed entries depend on the files and directories present on the SD card and whether test-entry creation is enabled.
