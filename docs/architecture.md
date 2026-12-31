# Architecture

**Proposed design.** The [workspace decision](adr/0001-upstream-zephyr.md)
is in use. The following components describe future firmware.

```mermaid
flowchart TD
    App[Application or sample] --> API[Public mesh API]
    API --> Runtime[Zephyr runtime]
    Runtime --> Core[Radio-independent protocol core]
    Core --> Codec[Packet codec]
    Core --> Policy[Duplicate cache and forwarding]
    Core --> Ack[Unicast reliability]
    Runtime --> Radio[Radio interface]
    Radio --> Adapter[Zephyr LoRa adapter]
    Adapter --> Driver[Upstream SX127x driver]
    Driver --> Board[Feather M0 LoRa]
    Radio --> Fake[Fake radio]
    Harness[Deterministic clock and RNG] --> Runtime
```

## Boundaries and ownership

| Component | Contract |
| --- | --- |
| Application | Supplies local identity, configuration and payloads. Owns presentation and sample logging. |
| Public C API | Starts and stops an instance, accepts sends, reports events and exposes counters. Specify buffer lifetime and callback context in Doxygen. |
| Runtime | Owns queues, packet storage, timers and the radio. Supplies time and randomness to the core and schedules actions. |
| Protocol core | Operates on bytes and explicit state. Returns validation, delivery, forwarding and ACK decisions without touching SPI or board definitions. |
| Radio interface | Describes configuration, TX completion, RX data, metadata and errors. Gives fake and real backends the same contract. |
| Zephyr adapter | Resolves the Devicetree device, invokes the upstream LoRa API and translates driver results. |

## Concurrency and failure handling

Use one execution context to serialize half-duplex radio operations. Inspect
blocking calls and cancellation in the pinned driver before choosing between a
dedicated thread and a private workqueue. Keep the system workqueue available.
An ISR should capture bounded event data and defer parsing and callbacks.

The proposed send path copies accepted payloads into a fixed pool before
returning. Reject a full queue with a documented error and count the event.
A receive callback may borrow its payload until it returns. Applications that
retain data must copy it. Resolve callback reentrancy and pending-send
cancellation during API review.

On TX completion, timeout or driver error, resolve ownership once, release
the buffer and restore reception or report a recoverable failure. Test late
events and stop requests against outstanding transactions.

## Memory and integration

Start with fixed-capacity queues, packet pools, duplicate entries and retry
slots. Budget each as capacity times entry size plus metadata, alignment
and stacks. Measure the [target image](testing.md) and stack high-water marks
before choosing capacities. The upstream sample's RAM figure excludes all mesh
components. Heap use after initialization requires a decision record.

When the library arrives, verify Zephyr module discovery from a consuming
sample in the manifest repository. If necessary, pass the project root through
`ZEPHYR_EXTRA_MODULES` at configure time and verify the selected sources.
External consumers should import the library once and control their own
workspace manifest.
