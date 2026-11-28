# Ethernet Socket Echo

This application demonstrates a TCP echo server using the Zephyr BSD Sockets API.

The application supports the Ethernet controllers available on the i.MX RT1176 board:

* ENET
* ENET1G

The Ethernet controller is selected using a Device Tree overlay during the build.

> **Important:** No Ethernet controller is selected by default. The user must explicitly select either `enet.overlay` or `enet1g.overlay`.

## Supported Configurations

| Overlay          | Ethernet Controller |
| ---------------- | ------------------- |
| `enet.overlay`   | ENET                |
| `enet1g.overlay` | ENET1G              |

Only one Ethernet overlay should be selected for a build.

---

## Overview

The application implements a simple TCP echo server.

The server listens for TCP connections and echoes received data back to the connected client.

The application uses the Zephyr BSD Sockets API, making the socket application portable across systems that support the BSD/POSIX socket interface.

The server uses:

* IPv4
* TCP
* BSD Sockets API

The default TCP server port is:

```text
4242
```

---

## Hardware Requirements

* Calixto i.MX RT1176 board
* Ethernet cable
* Host PC with an Ethernet interface
* Network connection between the board and host PC

---

## Selecting the Ethernet Controller

The Ethernet controller must be selected during the build using `EXTRA_DTC_OVERLAY_FILE`.

### Using ENET

To use the `enet` controller:

```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet.overlay"
```

Flash the application:

```bash
west flash
```

The resulting configuration is:

```text
ENET
 └── Ethernet MAC
      └── Network stack
           └── TCP socket
                └── Echo server
```

### Using ENET1G

To use the `enet1g` controller:

```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet1g.overlay"
```

Flash the application:

```bash
west flash
```

The resulting configuration is:

```text
ENET1G
 └── Ethernet MAC
      └── Network stack
           └── TCP socket
                └── Echo server
```

---

## Network Configuration

After the application starts, the board obtains or uses an IP address according to the network configuration in the application.

The assigned IP address can be checked from the UART console.

For example:

```text
IPv4 address: 192.168.1.100
```

The actual IP address depends on the network configuration.

The host PC and the board must be connected to the same network.

---

## Testing the Echo Server

Once the board has obtained an IP address, connect to the board from the host PC using TCP port `4242`.

For example, if the board IP address is:

```text
192.168.1.100
```

connect using:

```bash
telnet 192.168.1.100 4242
```

or using `nc`:

```bash
nc 192.168.1.100 4242
```

After the connection is established, type any text:

```text
Hello
```

The server should echo the received data back:

```text
Hello
```

---

## Switching Between ENET and ENET1G

When switching between Ethernet controllers, use a pristine build to ensure the previous Device Tree configuration is removed.

### ENET

```bash
west build -p always -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet.overlay"
```

### ENET1G

```bash
west build -p always -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet1g.overlay"
```

Then:

```bash
west flash
```

---

## Important Notes

* There is **no default Ethernet controller**.
* The user must explicitly select either `enet.overlay` or `enet1g.overlay`.
* Do not select both overlays in the same build.
* `enet.overlay` selects the `enet` controller.
* `enet1g.overlay` selects the `enet1g` controller.
* The Ethernet PHY configuration must match the physical Ethernet interface connected to the selected controller.
* The host PC and the board must be reachable on the same network.
* When changing Ethernet controllers, use a pristine build.

---

## Quick Reference

### ENET

```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet.overlay"
```

### ENET1G

```bash
west build -b imxrt1176_som/mimxrt1176/cm7 .\calixto-zephyr-app\apps\sockets_echo -- -DEXTRA_DTC_OVERLAY_FILE="enet1g.overlay"
```

### Flash

```bash
west flash
```

### Test

```bash
telnet <BOARD_IP> 4242
```

or:

```bash
nc <BOARD_IP> 4242
```
