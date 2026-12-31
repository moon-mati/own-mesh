# 0003 — LoRa role and RF configuration builds

On 2026-12-31 the sample built for both roles with RF disabled by default
and with RF explicitly enabled. This check used target builds and inspection
of generated files. No image was flashed during these checks.

## Environment

- Own Mesh `feature/lora-p2p` working tree based on `5677394`.
- Zephyr v4.4.2 at `dccb09599635bdff17633fa7e9dab014b91dce90`.
- LoRaMac-node at `fb00b383072518c918e2258b0916c996f2d4eebe`.
- Zephyr SDK 1.0.1, west 1.5.0, CMake 4.4.2 and Python 3.12.3.
- SHA-256 of the concatenated sample build inputs in relative path order,
  excluding the README: `52e18667f8b6252097481780677a8bcda8171b49704b82b3db000a49dd342af9`.

## Reproduction

Run from the repository root with the workspace environment active.
The enabled TX image starts sending on boot. Follow the
[bench procedure](../../samples/lora_p2p/README.md) before flashing.

```sh
out=$(mktemp -d)
export PARSETAB_DIR="$out"
west twister -T samples/lora_p2p -p adafruit_feather_m0_lora -j 2 --build-only \
    -O "$out/twister-retry" -x USER_CACHE_DIR="$out/cache"
for role in tx rx; do
    west build -b adafruit_feather_m0_lora -d "$out/$role" samples/lora_p2p -- \
        -DUSER_CACHE_DIR="$out/cache" -DEXTRA_CONF_FILE="$role.conf" \
        -DCONFIG_LORA_P2P_RF_ENABLED=y || break
done
west build -b adafruit_feather_m0_lora -d "$out/zero" samples/lora_p2p -- \
    -DUSER_CACHE_DIR="$out/cache" -DEXTRA_CONF_FILE=tx.conf \
    -DCONFIG_LORA_P2P_FREQUENCY_HZ=0 -DCONFIG_LORA_P2P_RF_ENABLED=y
../zephyr/scripts/checkpatch.pl --no-tree -f samples/lora_p2p/src/main.c
```

The first Twister invocation exited 1 when the sandbox blocked local process
communication. The retry exited 0 with two builds, zero failures and zero
executions. All three direct builds exited 0. Checkpatch exited 0 with zero
errors and warnings.

## Generated settings and linker reports

Each `zephyr/.config` selected the intended role. The four 916 MHz builds
produced these linker results for 232 KiB of application flash and 32 KiB
of RAM. TX requested 2 dBm with a 10000 ms delay between sends.

| Role | RF flag | FLASH | RAM |
| --- | --- | ---: | ---: |
| Twister TX | off | 34856 B | 9296 B |
| Twister RX | off | 34856 B | 9296 B |
| TX | on | 35164 B | 9296 B |
| RX | on | 35296 B | 9296 B |

At zero Hz, Kconfig warned about the unmet RF dependency and omitted the
enable symbol from the TX configuration. The generated frequency was zero.
The build logs also show the upstream `spi_bus_bridge` and `spi_bus_reg`
warnings. Twister passed unused CMake variables `TC_NAME` and `TC_RUNID`.
Runtime checks on hardware are tracked in the [bench record](0004-lora-bench.md).
