# 0001 — Feather M0 LoRa compile smoke test

**Result:** Successful target build with two reported Devicetree warnings.
The maintainer supplied the result. This record reviews the existing build
artifacts. The original run date and numeric exit code were unavailable.

## Scope and configuration

The application was upstream `zephyr/samples/hello_world` with the board
defaults and the sample's `prj.conf`. The [manifest](../../west.yml) reviewed
at `041d95d` pins the upstream version. The sample uses no Own Mesh firmware.

| Item | Value |
| --- | --- |
| Zephyr | `v4.4.2` (workspace checkout `dccb09599635bdff17633fa7e9dab014b91dce90`) |
| Board | `adafruit_feather_m0_lora` |
| SoC | `samd21g18a` (ATSAMD21G18A) |
| Zephyr SDK / GCC | 1.0.1 / 14.3.0 |
| west / Python / CMake | 1.5.0 / 3.12.3 / 4.4.2 |

The board qualifier in `build_info.yml` and `CONFIG_SOC` in `zephyr/.config`
both identify `samd21g18a`. The CMake cache and compiler metadata identify
the SDK path, Python interpreter and compiler version.

## Build and observations

The recorded west invocation, relative to the workspace root, was:

```sh
west build -b adafruit_feather_m0_lora -d build/smoke_test zephyr/samples/hello_world
```

| Region | Used | Available | Utilization |
| --- | ---: | ---: | ---: |
| FLASH | 11384 B | 232 KiB | 4.79% |
| RAM | 3912 B | 32 KiB | 11.94% |

The reported linker figures agree with the memory map and ELF segments.
To inspect an existing build from the workspace root with GNU binutils:

```sh
cd build/smoke_test
grep -A6 '^Memory Configuration' zephyr/zephyr.map
readelf -lW zephyr/zephyr.elf
```

The flash load image spans `0x2000` to `0x4C78` (exclusive). The RAM
segments occupy `0x28 + 0xF20` bytes. These figures describe linked regions.
Runtime stack high-water marks and the future mesh memory footprint are unknown.

The maintainer reported non-blocking `spi_bus_bridge` and `spi_bus_reg`
Devicetree warnings. The original console transcript was unavailable.
Capture their full text on a fresh build and inspect the generated Devicetree
before assessing the radio configuration.

## Pending physical validation

Flashing, boot, serial output, radio initialization, TX/RX, forwarding and
power measurements have no recorded results. The
[testing guide](../testing.md) defines the evidence for each stage.
