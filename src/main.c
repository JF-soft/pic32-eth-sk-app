/*
 * Copyright (c) 2026 Jonatan R. Fischer
 * SPDX-License-Identifier: Apache-2.0
 *
 * Aplicación out-of-tree de ejemplo para pic32_eth_sk (DM320004):
 * parpadea LED1 (RD0) a ~1 Hz, imprime la consola USB CDC y muestra
 * el estado del enlace Ethernet / dirección IPv4 por DHCP.
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/net_ip.h>
#include <zephyr/net/dhcpv4.h>
#include <zephyr/sys/printk.h>

#define SLEEP_TIME_MS 1000
#define LED0_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static bool dhcp_started;

static void net_status(void)
{
	struct net_if *iface = net_if_get_default();
	struct net_if_ipv4 *ipv4;
	char ip[NET_IPV4_ADDR_LEN] = "0.0.0.0";

	if (iface == NULL) {
		printk("ETH: no iface\n");
		return;
	}
	if (!dhcp_started && net_if_is_up(iface)) {
		net_dhcpv4_start(iface);
		dhcp_started = true;
	}
	ipv4 = iface->config.ip.ipv4;
	if (ipv4 != NULL && ipv4->unicast[0].ipv4.addr_type != NET_ADDR_ANY) {
		net_addr_ntop(AF_INET, &ipv4->unicast[0].ipv4.address.in_addr,
			      ip, sizeof(ip));
	}
	printk("ETH: link=%s ip=%s\n",
	       net_if_is_up(iface) ? "UP" : "DOWN", ip);
}

int main(void)
{
	int ret;
	bool led_state = true;
	unsigned count = 0;

	printk("Hello from Zephyr PIC32MX CDC console!\n");

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	while (1) {
		ret = gpio_pin_toggle_dt(&led);
		if (ret < 0) {
			return 0;
		}
		led_state = !led_state;
		printk("LED state: %s\n", led_state ? "ON" : "OFF");
		if ((++count % 5U) == 0U) {
			net_status();
		}
		k_msleep(SLEEP_TIME_MS);
	}
	return 0;
}
