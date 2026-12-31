# 0004 — Initial LoRa counter reception

The maintainer reported seven consecutive receives in one direction using
one FTDI adapter. The capture date, firmware revision, build and flash
commands, exit codes and toolchain are unknown. The two boards were reported
as 915 MHz Feather M0 LoRa variants. The RX startup log, board revisions,
antennas, separation, environment and trial boundaries were unavailable.

## Maintainer UART excerpts

The TX console showed the following startup lines and twelve local send
completions. Only the first and last TX counters are reproduced here.

```text
[00:00:00.219,000] <inf> lora_p2p: OWN_MESH_CONFIG role=TX frequency_hz=916000000 rf_enabled=1
[00:00:00.220,000] <inf> lora_p2p: radio@0 configured
[00:00:00.253,000] <inf> lora_p2p: TX counter=0
[00:01:50.617,000] <inf> lora_p2p: TX counter=11
```

The RX console showed the following packets.

```text
[00:00:04.888,000] <inf> lora_p2p: RX counter=16 RSSI=-87 dBm SNR=6 dB
[00:00:14.921,000] <inf> lora_p2p: RX counter=17 RSSI=-83 dBm SNR=6 dB
[00:00:24.954,000] <inf> lora_p2p: RX counter=18 RSSI=-80 dBm SNR=5 dB
[00:00:34.987,000] <inf> lora_p2p: RX counter=19 RSSI=-82 dBm SNR=6 dB
[00:00:45.019,000] <inf> lora_p2p: RX counter=20 RSSI=-80 dBm SNR=5 dB
[00:00:55.052,000] <inf> lora_p2p: RX counter=21 RSSI=-82 dBm SNR=6 dB
[00:01:05.085,000] <inf> lora_p2p: RX counter=22 RSSI=-82 dBm SNR=6 dB
```

The counters arrived 10.032 to 10.033 seconds apart. The excerpts cover
different counter ranges and use separate boot clocks. Sender attribution,
losses and delivery ratio cannot be established from these excerpts.

## Remaining checks for F1

Follow the [two-board procedure](../../samples/lora_p2p/README.md) and record
the [trial conditions](../testing.md). Save both startup configurations and
radio setup results. Capture a fixed set of sends from A to B, then repeat
from B to A. For each direction, match the four-byte little-endian counters
across both logs and report RSSI, SNR, gaps, duplicates, errors and the
ratio of unique matches to distinct sends. Keep each boot sequence separate.
