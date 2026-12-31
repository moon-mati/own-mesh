# Testing strategy

The [upstream smoke test](validation/0001-hello-world.md) and
[LoRa role builds and RF configuration checks](validation/0003-lora-rf-config.md) have records.
The [first bench capture](validation/0004-lora-bench.md) includes seven consecutive
receives. Follow the [sample procedure](../samples/lora_p2p/README.md) to collect
paired logs in both directions for requirement F1.

| Level | Method | Evidence to collect |
| --- | --- | --- |
| Inspection | Review manifest, pinned sources, configuration and generated Devicetree | Relevant paths, revisions and assumptions |
| Unit | Zephyr Ztest suites via Twister on `native_sim` | Byte vectors, failure cases, queue and cache bounds |
| Simulated integration | Fake links, injected time and seeded jitter | Ordered events and assertions for specific topologies and loss patterns |
| Target build | Compile each role for `adafruit_feather_m0_lora` | Exit code, warnings, configuration, linker report and image |
| Single board | Flash a known image and capture console output | Board identity, runner, boot log and observed output |
| Two boards | Exchange numbered messages both ways | Paired TX/RX logs and link measurements |
| Three or more boards | Control direct reachability, then enable a relay | Per-hop logs and relay-disabled control |
| Power | Joulescope JS220 with timed radio events | Current traces, supply voltage, integration windows and energy |
| CI | Repeat target builds and host tests in a clean workspace | Workflow revision, check results and artifacts |

## Available checks

From the repository root, build both role fragments with RF disabled:

```sh
west twister -T samples/lora_p2p -p adafruit_feather_m0_lora --build-only
```

Check the role, center frequency and RF enable flag in each generated `.config`. For full radio
path builds and the bench procedure, see the [sample guide](../samples/lora_p2p/README.md).

Use the [setup guide](getting_started.md) first. From the workspace root:

```sh
west build -b adafruit_feather_m0_lora -d build/smoke_test zephyr/samples/hello_world
```

Check the exit status and linker report. Capture the complete configure log on
a fresh run. A successful build establishes that the sample links for the
target. Report runtime and RF results only from separate experiments.

## Planned host checks

Once the first suites exist, run the following from `own-mesh/` with the
workspace environment active and the native simulation prerequisites installed:

```sh
west twister -T tests -p native_sim
```

Start with the affected suite path in place of `tests`. Record executed,
skipped and failed cases. Test exact byte order, length boundaries, unknown
flags, cache eviction and timer wrap. Model A–B–C with the A–C link disabled.
Inject duplicates, lost ACKs, delayed completions, busy radio and queue overflow.
Record the seed, event schedule and simulated link model.

## Planned bench checks

1. Record the [hardware configuration](hardware.md), build each role in a
   separate directory and identify each board before flashing. Check boot
   output first. Capture build warnings separately from runtime failures.
2. Verify antennas, radio variants and local operating constraints. Set a
   packet count, interval and duration before the trial. Exchange counters
   A to B, then B to A. Match each receive to its origin and packet ID.
3. For relay testing, first measure the direct path with B disabled. Enable
   B and correlate the ingress and egress hop limit with reception at C.
   Retain the control run. A two-node run can only establish a direct link.
4. For power tests, record the supply path, instrument settings, sampling
   rate, board peripherals and logging configuration. Align traces with TX,
   RX and idle intervals. Include retries and specify the measurement window.

## Reporting

Use the [validation format](validation/README.md). Save both complete `OWN_MESH_CONFIG` lines with each benchmark. Check that the
roles are complementary, `frequency_hz` matches and both logs show `rf_enabled=1`.
Verify that radio setup succeeded before counting transmissions. Record commits, build
flags, board revisions, RF parameters, antennas, distance, environment,
duration and equipment. Separate directions and traffic classes.

- **Packet delivery ratio** = unique packets received at the intended sink
  divided by distinct packets originated for that sink. Report both counts.
  Retries share the original identity. An empty trial has undefined PDR.
- **Link and timing** — report RSSI in dBm, SNR in dB, retries and round-trip
  time in ms. Report one-way latency only with documented clock synchronization
  and uncertainty.
- **Memory** — record linked FLASH/RAM separately from observed peak stack
  and queue occupancy.
- **Energy** — integrate voltage times current over the trial and divide by
  delivered messages. Report total energy when no messages arrive.
