# Requirements

**Status:** Proposed acceptance criteria. The [upstream build](validation/0001-hello-world.md)
establishes a toolchain baseline. All Own Mesh behavior below is pending.

Own Mesh should carry short messages and sensor readings between small
battery-powered nodes without a gateway. Start with two Feather M0 LoRa boards.
Introduce a third node for physical forwarding tests.

## Functional requirements

| ID | Required behavior | Acceptance evidence |
| --- | --- | --- |
| F1 | Exchange numbered raw LoRa frames directly. | Build both roles and match counters, payload, RSSI and SNR in two-board logs in both directions. |
| F2 | Encode and validate a bounded, versioned frame. | Match published byte vectors and reject malformed, oversized and unsupported frames before delivery. |
| F3 | Start and stop a node, enqueue sends, deliver received messages and expose statistics. | Exercise lifecycle errors, busy radio, event ordering, full queues and direct exchange. |
| F4 | Suppress duplicate deliveries within a defined window. | Test repeated source and packet IDs, independent sources, expiry and full-cache eviction. |
| F5 | Relay eligible packets within a hop limit. | Exercise an A–B–C line, a loop and a zero-hop case with a fake radio. Record physical relay results separately. |
| F6 | Support bounded retries for acknowledged unicast. | Inject lost data, lost ACKs, stale ACKs and duplicates. Verify retry exhaustion, single delivery and silent broadcast recipients. |
| F7 | Carry a sample sensor reading. | Build a documented sample and compare decoded values and units with the input. |

## Constraints and quality criteria

| ID | Constraint | Acceptance evidence |
| --- | --- | --- |
| Q1 | Fit the board's 232 KiB application region and 32 KiB RAM. | Report linker regions for each target image and measure stack and queue peaks under load before setting operating margins. |
| Q2 | Bound memory, work and airtime. | Document capacities, overflow, retry and expiry policies. Exercise saturation. Require an ADR for heap use after initialization. |
| Q3 | Isolate radio hardware from protocol policy. | Run core tests with deterministic inputs on the host and build the Zephyr adapter on the board target. |
| Q4 | Make results repeatable. | Record revisions, exact commands, configuration and outcomes under [validation](validation/README.md). |
| Q5 | Limit initial use to non-sensitive lab traffic. | Identify plaintext limitations in samples and review a threat model before introducing security features. |

## Scope limits

The initial release excludes guaranteed delivery, high throughput, general IP
networking, mobile clients and production security. The protocol uses raw LoRa.
LoRaWAN and Meshtastic compatibility require separate specifications and tests.
See the [roadmap](roadmap.md) for the order of delivery.
