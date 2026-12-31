# Validation records

| ID | Subject | Evidence | Result |
| --- | --- | --- | --- |
| [0001](0001-hello-world.md) | Zephyr `hello_world` on the Feather M0 LoRa target | Maintainer report and local build artifacts | Compiled with warnings. Hardware pending. |
| [0002](0002-lora-p2p.md) | LoRa point-to-point counter | Feather M0 linker reports and temporary host checks | Both roles built. RF pending. |
| [0003](0003-lora-rf-config.md) | Configurable 916 MHz starting point | Generated Kconfig and linker reports | Both roles built with RF off and on. RF off by default. |
| [0004](0004-lora-bench.md) | Initial two-board trial | Maintainer UART excerpts | Seven consecutive receives. Paired bidirectional logs pending. |

Use a new numbered record for each experiment. Preserve the original result
when later runs differ. Include the date or mark it unknown, purpose, source
revisions, toolchain, command, exit status, observations and limitations.
Identify which facts came from the operator and which came from artifacts.

Follow the [testing guide](../testing.md) for measurements. Include sanitized
logs or a stable reference when available. Omit credentials, personal paths,
private identifiers and generated build directories. Record a missing log
or unexecuted step explicitly.
