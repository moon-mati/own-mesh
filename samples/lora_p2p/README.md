# LoRa point-to-point counter

Build one transmitter (TX) and one receiver (RX) for two Adafruit Feather M0
LoRa boards. This sample exercises Zephyr's raw LoRa API directly. It sends
a plaintext test counter. Use a controlled link because any matching four-byte
payload can look like a counter. The sample has no mesh header or peer identity.

**Evidence:** [Both roles compile](../../docs/validation/0003-lora-rf-config.md).
The [first bench capture](../../docs/validation/0004-lora-bench.md) shows seven
consecutive receives. Both lab boards are reported as 915 MHz variants.
The board target alone cannot identify the RF matching network or antenna.

## Build with RF disabled

Activate the [workspace environment](../../docs/getting_started.md) and run
these commands from the `own-mesh/` repository. The default role is RX.
Each fragment selects exactly one role in the Kconfig choice.

```sh
west build -p always -b adafruit_feather_m0_lora -d build/p2p-tx samples/lora_p2p -- -DEXTRA_CONF_FILE=tx.conf
west build -p always -b adafruit_feather_m0_lora -d build/p2p-rx samples/lora_p2p -- -DEXTRA_CONF_FILE=rx.conf
```

The two confirmed 915 MHz variants use **916000000 Hz** as the initial
center frequency for the Chile bench plan. Kconfig selects the frequency
independently of the RF enable switch. Both roles default to
`CONFIG_LORA_P2P_RF_ENABLED=n`. The application logs the settings and exits
before modem configuration, sending or receiving. Zephyr still initializes
the device at boot. Keep RF disabled if either board variant is unknown.

Twister can build the same two configurations:

```sh
west twister -T samples/lora_p2p -p adafruit_feather_m0_lora --build-only
```

## Prepare a bench pair

Confirm the exact center frequency for the site, matching 915 MHz hardware
and antennas, permitted power, channel access rules and airtime budget first.
Check the [hardware guide](../../docs/hardware.md). The build system checks
numeric bounds. The operator must check band compatibility and local rules.

Once the conditions above have been verified, explicitly enable both roles.
These commands use the initial Kconfig center frequency. If a different
channel is required, pass `-DCONFIG_LORA_P2P_FREQUENCY_HZ="$FREQ_HZ"` on
both builds with the verified value in Hz. Setting the frequency alone leaves
RF disabled. Zero always disables it.

A configured TX image starts sending immediately after radio setup on boot.

```sh
for role in rx tx; do
    west build -p always -b adafruit_feather_m0_lora -d "build/bench-$role" samples/lora_p2p -- \
        -DEXTRA_CONF_FILE="$role.conf" -DCONFIG_LORA_P2P_RF_ENABLED=y || break
done
```

Review both `build/bench-*/zephyr/.config` files before flashing. Use the
same frequency on both boards. Rebuild pristine when changing RF settings
to avoid cached CMake options.

| Setting | Value |
| --- | --- |
| Frequency | `CONFIG_LORA_P2P_FREQUENCY_HZ` in Hz, default 916000000 |
| RF enable | `CONFIG_LORA_P2P_RF_ENABLED` defaults to `n` for both roles |
| Bandwidth, spreading factor, coding rate | 125 kHz, SF7, 4/5 |
| Preamble and header | 8 symbols, explicit header |
| Sync word, IQ and payload CRC | Private (0x12), normal IQ, 16-bit CRC enabled |
| TX output | `CONFIG_LORA_P2P_TX_POWER_DBM` defaults to 2 dBm, range 2–17 dBm on PA_BOOST |
| TX delay | `CONFIG_LORA_P2P_TX_INTERVAL_MS` defaults to 10000 ms after each successful send |
| RX timeout | 30 s per blocking receive |

Power is a driver request. The actual radiated power and airtime must be
verified for the setup. The delay excludes transmission and scheduling time.

## Benchmark configuration

Capture the `OWN_MESH_CONFIG` line from each UART at every boot. Example
for an RF-disabled TX build:

```text
OWN_MESH_CONFIG role=TX frequency_hz=916000000 rf_enabled=0
```

The frequency comes from the same modem configuration passed to
`lora_config()`. The flag records the build setting. Check for the subsequent
device configuration success log before interpreting traffic. Archive both
startup lines with the trial ID, firmware revision and paired counter logs.

## Payload and logs

The single application thread owns the radio and the buffers throughout each
blocking call. TX starts at zero and writes exactly four little-endian bytes
using `sys_put_le32()`. For example, counter `0x12345678` yields `78 56 34 12`.
A successful local send increments the unsigned counter modulo 2^32. Each boot
starts a new sequence. TX completion gives no delivery confirmation.

RX uses a five-byte buffer because Zephyr v4.4.2's synchronous SX12xx backend
copies the smaller of the buffer capacity and frame length. The extra byte
distinguishes oversized packets from exact four-byte packets. RX decodes only
four-byte results with `sys_get_le32()`. The radio supplies signed RSSI and SNR
for each accepted packet.

Expected log format, with illustrative values:

```text
TX counter=42
RX counter=42 RSSI=-92 dBm SNR=-7 dB
```

## Physical test procedure

1. Fit antennas and connect each board's SERCOM0 console at 115200 8N1 using
   a 3.3 V UART adapter and common ground. Capture each log separately.
2. Identify the RX board and its bootloader port. Enter the bootloader by
   double-tapping reset. With only the intended board in bootloader mode,
   run `west flash -d build/bench-rx`. Check the role and frequency log.
3. Repeat for the TX board with `west flash -d build/bench-tx` after verifying
   the RF setup. Stop the transmitter after the predetermined trial window.
4. Compare TX and RX counters for a fixed run, for example 20 sends. Record
   unique matches, gaps, duplicates, RSSI, SNR and errors. Swap roles for
   the reverse direction. Keep runs separate across resets.
5. Preserve paired logs and [test conditions](../../docs/testing.md). Report
   the delivery ratio for each direction and identify missing evidence.

## Troubleshooting

- **Device unavailable** — inspect the `lora0` alias, SPI bus and reset wiring.
  The target uses the existing `semtech,sx1276` node and upstream SX127x
  driver with the LoRaMac-node backend. The application uses raw LoRa only.
- **Radio disabled** — inspect the RF enable flag and frequency in the final Kconfig output.
- **Configuration or send failure** — the sample logs the negative error code
  and stops. It never retries a failed send.
- **RX timeout** — a quiet 30-second window returns `-EAGAIN`. Listening
  resumes. Check frequency, modulation, antennas, DIO0 and the TX log.
- **RX error** — a receive error (`-EIO`) or invalid length discards that
  observation and reopens RX. Other negative errors stop the sample.
  RSSI and SNR are meaningful only after a successful receive.
