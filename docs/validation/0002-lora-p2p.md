# 0002 — Feather M0 LoRa point-to-point builds

**Result:** Both roles linked for `adafruit_feather_m0_lora`. Host checks
used simulated inputs. Physical radio operation and F1 acceptance are pending.

## Environment

- Build date: 2026-12-31 (UTC, from the artifact timestamp).
- Own Mesh: `feature/lora-p2p` worktree based on `5677394`.
- Zephyr v4.4.2: `dccb09599635bdff17633fa7e9dab014b91dce90`. LoRaMac-node: `fb00b383072518c918e2258b0916c996f2d4eebe`.
- Target: Adafruit Feather M0 LoRa, SAMD21G18A, upstream SX127x driver.
- Zephyr SDK 1.0.1, Arm GCC 14.3.0, Python 3.12.3, west 1.5.0, CMake 4.4.2.
- SHA-256 of the concatenated sample build inputs, sorted by relative path,
  excluding the README: `1151decda73b25693854109dd5aae20c8ba6db2e16a0124031a05534d8d5fdd5`.

## Reproduce the target builds

Run from the repository root with the workspace virtual environment active.
Use fresh output directories. The operator identified both boards as 915 MHz
variants. The explicit 915000000 Hz input exercises the complete radio paths
at compile time. This value is a build parameter only. **Keep these test
images off hardware.** A configured transmitter starts sending on boot.
Select an approved channel separately using the [sample guide](../../samples/lora_p2p/README.md).

```sh
out=$(mktemp -d)
export PARSETAB_DIR="$out"
west build -b adafruit_feather_m0_lora -d "$out/tx-915" samples/lora_p2p -- \
    -DUSER_CACHE_DIR="$out/cache" -DEXTRA_CONF_FILE=tx.conf -DCONFIG_LORA_P2P_FREQUENCY_HZ=915000000
west build -b adafruit_feather_m0_lora -d "$out/rx-915" samples/lora_p2p -- \
    -DUSER_CACHE_DIR="$out/cache" -DEXTRA_CONF_FILE=rx.conf -DCONFIG_LORA_P2P_FREQUENCY_HZ=915000000
west twister -T samples/lora_p2p -p adafruit_feather_m0_lora -j 2 --build-only \
    -O "$out/final-twister" -x USER_CACHE_DIR="$out/cache"
../zephyr/scripts/checkpatch.pl --no-tree -f samples/lora_p2p/src/main.c
```

Both west builds exited 0. Twister exited 0 with two frequency-disabled
builds, zero failed builds and zero executions. Checkpatch exited 0 with
zero errors and zero warnings. The sandbox initially blocked writes to the
workspace cache and Twister's local process socket (exit 1 each). The final
runs used a temporary cache and local process communication.

## Linker results

The following measurements use the two explicit-frequency images, with
Zephyr UART logging enabled. TX requested 2 dBm and a 10000 ms delay after
each successful send. Both roles use SF7, 125 kHz bandwidth and CR 4/5.

| Role | FLASH / 232 KiB | FLASH used | RAM / 32 KiB | RAM used |
| --- | ---: | ---: | ---: | ---: |
| TX | 35180 B | 14.81% | 9296 B | 28.37% |
| RX | 35296 B | 14.86% | 9296 B | 28.37% |

The linker report agrees with the ELF load segments and the region sizes
in `zephyr.map`. Inspect each build with these commands:

```sh
for role in tx rx; do
    grep -A6 '^Memory Configuration' "$out/$role-915/zephyr/zephyr.map"
    readelf -lW "$out/$role-915/zephyr/zephyr.elf"
done
```

The percentages use the application partition and SRAM. Runtime stack
high-water marks, timing and actual transmit power remain unknown. The
[upstream baseline](0001-hello-world.md) used a different application
and logging configuration.

## Source and artifact inspection

- The generated `zephyr/.config` files select opposite roles, the requested
  frequency, `CONFIG_LORA_SX127X`, the LoRaMac-node backend, SAM0 SPI, GPIO,
  EIC and UART logging. The build logs include SX127x and SX1276 objects.
- Both `zephyr/zephyr.dts` files resolve `lora0` to `semtech,sx1276`
  on SERCOM4 with chip select PA06, reset PA08, DIO0 PA09 and PA_BOOST.
- DTC reported `spi_bus_bridge` because the SPI controller node is named
  `sercom@42001800`. Its dependent check `spi_bus_reg` could not run.
  Both images linked. SPI transfer and interrupt operation need bench checks.
- Twister's CMake logs also reported unused `TC_NAME` and `TC_RUNID`.
  Both generated role configurations were inspected at frequency zero.

## Supplemental host experiment

A temporary harness compiled the sample on `native_sim/native/64` with host
GCC 13.3.0, a fake device, captured log calls and the TX delay stubbed out.
The harness was external to the PR. These exploratory checks require the
same injected inputs to recreate them. The sample Twister scenarios cover
target compilation only.

| Input | Observed assertion result |
| --- | --- |
| TX successes for counters 0 through 256, then `-EBUSY` | 257 four-byte little-endian sends logged, including the carry at 256. The next error stopped TX. |
| RX timeout, `-EIO`, lengths 0, 1, 2, 3, 5 and 255, valid four bytes, then `-EBUSY` | RX continued after timeout and receive error, discarded all six malformed lengths, decoded `78 56 34 12` as 305419896 with injected −92 dBm and −7 dB, then stopped on the busy error. |
| TX with frequency zero | Returned `-EINVAL` before modem configuration or a send. |

Each temporary host build and each simulator invocation exited 0. The
following commands show the host runs with the temporary harness as
`$out/fake`. It included the sample source with the entry point renamed,
a fake LoRa API table and assertions on the results above.

```sh
for role in rx tx tx0; do
    frequency=915000000
    option=TX
    if [ "$role" = rx ]; then option=RX; fi
    if [ "$role" = tx0 ]; then frequency=0; fi
    west build -b native_sim/native/64 -d "$out/host-$role" "$out/fake" -- \
        -DUSER_CACHE_DIR="$out/cache" "-DCONFIG_LORA_P2P_$option=y" \
        -DCONFIG_LORA_P2P_FREQUENCY_HZ="$frequency"
    timeout 5 "$out/host-$role/zephyr/zephyr.exe" -stop_at=1
done
```

The simulator exercised application logic with synthetic data.

## Outstanding bench work

Flash only after confirming operating settings and antennas. Verify boot,
device readiness, TX completion interrupts and matching RX counters with
measured RSSI and SNR in both directions. Follow the
[two-board procedure](../../samples/lora_p2p/README.md) and create a separate
validation record with the paired logs. No device was flashed during this run.
