# Own Mesh

Own Mesh is an independent project to build a lightweight mesh stack for
low-rate messages and sensor telemetry over raw LoRa. The initial lab setup
will use two Adafruit Feather M0 LoRa boards running upstream Zephyr.

**Project status — foundation.** The [west manifest](west.yml) pins Zephyr
to `v4.4.2`. The upstream `hello_world` sample compiled for
`adafruit_feather_m0_lora`. The [build record](docs/validation/0001-hello-world.md)
covers compilation only. Own Mesh firmware, on-board execution and radio
exchange are pending.

## Reproduce the baseline

From the root of an initialized west workspace with the Python environment
active, run the following command. For a fresh checkout, follow the
[setup guide](docs/getting_started.md).

```sh
west build -b adafruit_feather_m0_lora -d build/smoke_test zephyr/samples/hello_world
```

Look for `build/smoke_test/zephyr/zephyr.elf` and the linker memory report.
The first planned radio experiment is a two-board point-to-point exchange.

## Documentation

| Question | Guide |
| --- | --- |
| What should the stack do? | [Requirements and acceptance criteria](docs/requirements.md) |
| How will it fit in 32 KiB of RAM? | [Architecture](docs/architecture.md) and [decision records](docs/adr/README.md) |
| What might a packet look like? | [Draft protocol](docs/protocol.md) |
| How are the boards connected? | [Hardware](docs/hardware.md) |
| What evidence do we have? | [Testing strategy](docs/testing.md) and [validation records](docs/validation/README.md) |
| What comes next? | [Roadmap](docs/roadmap.md) |

The proposed protocol targets occasional small packets. Guaranteed delivery,
production security, LoRaWAN and Meshtastic interoperability are outside the
initial scope. Use only non-sensitive test data in future plaintext trials.

## Contributing

Read the [contribution guide](CONTRIBUTING.md) before opening a pull request.
Own Mesh uses the [Apache License, Version 2.0](LICENSE).
