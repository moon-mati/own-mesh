# Validation records

| ID | Subject | Evidence | Result |
| --- | --- | --- | --- |
| [0001](0001-hello-world.md) | Zephyr `hello_world` on the Feather M0 LoRa target | Maintainer report and local build artifacts | Compiled with warnings. Hardware pending. |

Use a new numbered record for each experiment. Preserve the original result
when later runs differ. Include the date or mark it unknown, purpose, source
revisions, toolchain, command, exit status, observations and limitations.
Identify which facts came from the operator and which came from artifacts.

Follow the [testing guide](../testing.md) for measurements. Include sanitized
logs or a stable reference when available. Omit credentials, personal paths,
private identifiers and generated build directories. Record a missing log
or unexecuted step explicitly.
