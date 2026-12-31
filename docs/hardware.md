# Hardware

**Status:** The maintainer identified both Feather M0 LoRa boards as 915 MHz
variants and [reported reception](validation/0004-lora-bench.md) in one direction.
Physical revisions and antenna details remain unknown.
The [point-to-point sample](../samples/lora_p2p/README.md) uses the upstream
board definition without an overlay.

## Initial lab target

Plan for two Adafruit Feather M0 LoRa boards with RFM95 modules. Zephyr uses
`adafruit_feather_m0_lora` and identifies the ATSAMD21G18A as `samd21g18a`.
The Cortex-M0+ runs at 48 MHz with 32 KiB SRAM and 256 KiB physical flash.

| Flash partition | Start | Size |
| --- | --- | ---: |
| SAM-BA bootloader | `0x00000` | 8 KiB |
| Application code | `0x02000` | 232 KiB |
| Storage | `0x3C000` | 16 KiB |

The linker uses the code partition for the [sample build](validation/0001-hello-world.md).
Compare future images against that region.

## Board connections

The upstream [board Devicetree](https://github.com/zephyrproject-rtos/zephyr/blob/v4.4.2/boards/adafruit/feather_m0_lora/adafruit_feather_m0_lora.dts)
defines the following connections. Check the generated `zephyr/zephyr.dts`
after applying any future overlays.

| Function | Zephyr configuration |
| --- | --- |
| Onboard radio | `lora0` alias, `semtech,sx1276`, SERCOM4 SPI, chip select PA06 |
| Radio control | Active-low reset PA08, DIO input PA09 |
| Console | SERCOM0 UART, 115200 baud, Feather RX pin 0 and TX pin 1 |

For future console capture, cross TX and RX with a 3.3 V USB-to-UART adapter
and connect a common ground. Identify each board and serial port separately.
The [board guide](https://github.com/zephyrproject-rtos/zephyr/blob/v4.4.2/boards/adafruit/feather_m0_lora/doc/index.rst)
describes the bootloader and pin assignments.

## Planned two-node setup

```mermaid
flowchart LR
    A[Board A] <-->|Direct LoRa link| B[Board B]
    A --> LA[Serial log A]
    B --> LB[Serial log B]
```

The initial Chile bench setting is 916000000 Hz for the two reported 915 MHz
boards. The [sample](../samples/lora_p2p/README.md) keeps RF disabled by default.
Keep it disabled whenever a board variant or site conditions are uncertain.
Before enabling the radio, check the markings and antenna on each board.
Verify frequency, power and airtime limits for the site. Record the frequency,
bandwidth, spreading factor, coding rate, preamble, sync word, CRC, header
mode and transmit power. Match the link settings on both nodes.

Start with a counter in one direction, then swap roles and retain both logs.
A physical relay experiment requires a third node and a controlled direct path.
See the [test procedure](testing.md).
