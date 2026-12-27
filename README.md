# Aplicación de ejemplo para `pic32_eth_sk` (DM320004)

Blinky (~1 Hz en LED1 / RD0) con `printk()` por consola USB CDC ACM en J5.

## Compilación y grabación

Desde la raíz del árbol de trabajo con Zephyr y el SDK configurados:

```bash
source ./dev-env.sh
west build -b pic32_eth_sk -d build/app -p always app
west flash -d build/app --runner=pic32sk
```

`west flash` escribe solo la memoria flash de programa (PFM) y deja el
bootloader y `DEVCFG` intactos (en la placa `DEVCFG2=0xFFF879D9`, con el PLL
USB habilitado a 48 MHz).

## Consola

El puerto CDC aparece como `/dev/ttyACM0` (`04d8:000a`). Ábrelo con:

```bash
picocom -b 115200 --imap lfcrlf /dev/ttyACM0
```

Cada segundo se imprime `LED state: ON` / `LED state: OFF` junto al toggle
del LED. J1/SKDE (`04d8:00e0`) queda libre para GDB (`zdebug app`).

## Licencia

SPDX-License-Identifier: Apache-2.0
