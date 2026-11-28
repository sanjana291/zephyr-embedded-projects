
/*
 * Copyright (c) 2017 Linaro Limited
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>
#include <stdint.h>
#include <string.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>
#include <zephyr/net/socket.h>
#include <zephyr/net/phy.h>
#include <zephyr/net/mii.h>

#define BIND_PORT 4242
#define RX_BUF_SIZE 128

LOG_MODULE_REGISTER(socket_echo, LOG_LEVEL_INF);

#if DT_NODE_EXISTS(DT_NODELABEL(dp83822))
#define APP_PHY_NODE DT_NODELABEL(dp83822)
#elif DT_NODE_EXISTS(DT_NODELABEL(phy))
#define APP_PHY_NODE DT_NODELABEL(phy)
#else
#error "No PHY node found. Check your board devicetree."
#endif

static const struct device *phy_dev;

/* PHY link-state callback */
static void eth_phy_link_cb(const struct device *dev,
                            struct phy_link_state *state,
                            void *user_data)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(user_data);

    if (!state->is_up) {
        LOG_INF("PHY link DOWN");
        return;
    }

    if (PHY_LINK_IS_SPEED_1000M(state->speed)) {
        LOG_INF("PHY link UP - 1000 Mb/s, %s duplex",
                PHY_LINK_IS_FULL_DUPLEX(state->speed) ? "full" : "half");
    } else if (PHY_LINK_IS_SPEED_100M(state->speed)) {
        LOG_INF("PHY link UP - 100 Mb/s, %s duplex",
                PHY_LINK_IS_FULL_DUPLEX(state->speed) ? "full" : "half");
    } else if (PHY_LINK_IS_SPEED_10M(state->speed)) {
        LOG_INF("PHY link UP - 10 Mb/s, %s duplex",
                PHY_LINK_IS_FULL_DUPLEX(state->speed) ? "full" : "half");
    } else {
        LOG_INF("PHY link UP - speed encoding: 0x%x", state->speed);
    }
}

/* Initialize PHY monitoring */
static int app_init_phy_monitoring(void)
{
    int ret;

    phy_dev = DEVICE_DT_GET(APP_PHY_NODE);

    if (!device_is_ready(phy_dev)) {
        LOG_ERR("PHY device is not ready");
        return -ENODEV;
    }

    ret = phy_link_callback_set(phy_dev, eth_phy_link_cb, NULL);
    if (ret < 0) {
        LOG_ERR("Failed to register PHY callback: %d", ret);
        return ret;
    }

    return 0;
}

/* Read PHY Basic Mode Status Register */
static void app_read_phy_status(void)
{
    uint32_t val;
    int ret;

    ret = phy_read(phy_dev, MII_BMSR, &val);
    if (ret < 0) {
        LOG_ERR("Failed to read PHY BMSR: %d", ret);
        return;
    }

    LOG_INF("PHY BMSR = 0x%04x", (unsigned int)(val & 0xffff));
    LOG_INF("Link status: %s", (val & BIT(2)) ? "UP" : "DOWN");
    LOG_INF("Auto-negotiation complete: %s",
            (val & BIT(5)) ? "YES" : "NO");
    LOG_INF("100BASE-TX full duplex capable: %s",
            (val & BIT(14)) ? "YES" : "NO");
    LOG_INF("10BASE-T full duplex capable: %s",
            (val & BIT(12)) ? "YES" : "NO");
}

/* Send all bytes, handling partial sends */
static int send_all(int sock, const char *buf, size_t len)
{
    size_t sent = 0;

    while (sent < len) {
        int ret = zsock_send(sock, buf + sent, len - sent, 0);

        if (ret < 0) {
            return -errno;
        }

        if (ret == 0) {
            return -EPIPE;
        }

        sent += (size_t)ret;
    }

    return 0;
}

int main(void)
{
    int serv;
    int ret;
    int counter = 0;

    struct sockaddr_in bind_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = htonl(INADDR_ANY),
        .sin_port = htons(BIND_PORT),
    };

    ret = app_init_phy_monitoring();
    if (ret < 0) {
        LOG_ERR("PHY monitoring initialization failed: %d", ret);
        return ret;
    }

    app_read_phy_status();

    serv = zsock_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serv < 0) {
        LOG_ERR("Socket creation failed: errno=%d", errno);
        return -errno;
    }

    ret = zsock_bind(serv, (struct sockaddr *)&bind_addr,
                     sizeof(bind_addr));
    if (ret < 0) {
        LOG_ERR("Bind failed: errno=%d", errno);
        zsock_close(serv);
        return -errno;
    }

    ret = zsock_listen(serv, 5);
    if (ret < 0) {
        LOG_ERR("Listen failed: errno=%d", errno);
        zsock_close(serv);
        return -errno;
    }

    LOG_INF("TCP echo server listening on port %d", BIND_PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        char addr_str[INET_ADDRSTRLEN] = "unknown";
        int client;

        client = zsock_accept(serv,
                              (struct sockaddr *)&client_addr,
                              &client_addr_len);

        if (client < 0) {
            LOG_ERR("Accept failed: errno=%d", errno);
            continue;
        }

        if (zsock_inet_ntop(AF_INET, &client_addr.sin_addr,
                            addr_str, sizeof(addr_str)) == NULL) {
            strcpy(addr_str, "unknown");
        }

        LOG_INF("Connection #%d from %s", counter++, addr_str);

        while (1) {
            char buf[RX_BUF_SIZE];
            int len;

            len = zsock_recv(client, buf, sizeof(buf), 0);

            if (len == 0) {
                /* Client disconnected normally */
                break;
            }

            if (len < 0) {
                LOG_ERR("Receive failed: errno=%d", errno);
                break;
            }

            ret = send_all(client, buf, (size_t)len);
            if (ret < 0) {
                LOG_ERR("Send failed: %d", ret);
                break;
            }
        }

        zsock_close(client);
        LOG_INF("Connection from %s closed", addr_str);
    }

    /* Normally unreachable */
    zsock_close(serv);
    return 0;
}
