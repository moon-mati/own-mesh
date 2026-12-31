# Protocol draft

**Status:** Design proposal. No codec, wire version or interoperable endpoint
exists yet. [ADR 0003](adr/0003-wire-format.md) tracks the step 03 decision.
The intended transport is one raw LoRa frame per packet.

## Candidate v1 data frame

Offsets start at zero. The proposal uses unsigned integers, little-endian
for multibyte values, with explicit byte serialization. Native C structure
layout must never determine the wire representation.

| Offset | Bytes | Field | Proposed meaning |
| ---: | ---: | --- | --- |
| 0 | 1 | `protocol_version` | Select the decoding rules |
| 1 | 1 | `message_type` | Distinguish data from control traffic |
| 2 | 4 | `source_node_id` | Original sender |
| 6 | 4 | `destination_node_id` | Unicast target or broadcast |
| 10 | 4 | `packet_id` | Sender-assigned identifier |
| 14 | 1 | `hop_limit` | Remaining relay operations |
| 15 | 1 | `flags` | Type-specific options |
| 16 | 0–64 | Payload | Remaining frame bytes |

The candidate header occupies 16 bytes. Check the received length against
16–80 bytes before subtracting 16 or reading fields. Reject unsupported
versions, types, reserved flag bits, invalid addresses and type-specific
lengths before accessing the payload or updating state. The codec review must
decide whether empty data is legal and assign the version, type and flag values.

## Addressing and forwarding

Reserve `0xFFFFFFFF` for the broadcast destination. Choose remaining reserved
IDs and a reset-safe packet ID policy before freezing the format. Keep
`(source_node_id, packet_id)` stable across retries and relays. Size the
duplicate window to cover forwarding delays and retries. Define expiry,
eviction under pressure and wraparound behavior.

```mermaid
flowchart TD
    RX[Received frame] --> Valid{Valid frame?}
    Valid -->|No| Drop[Discard]
    Valid -->|Yes| Seen{Identity cached?}
    Seen -->|Yes| Dup[Suppress delivery and relay]
    Seen -->|No| Cache[Remember identity]
    Cache --> Local{Local or broadcast?}
    Local -->|Yes| Deliver[Deliver once]
    Local -->|No| Relay{Eligible with hops left?}
    Deliver --> Relay
    Relay -->|Yes| Wait[Schedule bounded jitter]
    Relay -->|No| Done[Finish]
    Wait -->|Redundant copy heard| Done
    Wait -->|Still eligible| TX[Decrement once and forward]
```

The diagram covers data frames. A zero hop limit permits local consumption.
A final unicast destination stops forwarding. A relay preserves the original
identity and reduces the remaining limit by one on its outgoing copy.
[ADR 0002](adr/0002-managed-flooding.md) discusses redundant relay traffic.

## Reliability and radio state

The proposed sender switches from RX to TX, returns to RX after transmission
and waits for a matching ACK only for acknowledged unicast. On timeout it
backs off and retries up to a configured limit, then reports exhaustion.
Broadcast recipients never send ACKs.

A duplicate unicast at its destination may trigger another ACK while
suppressing a second delivery. Define the ACK encoding, peer and packet
correlation, retry timing, relay policy for ACKs and handling of late events
before implementing reliability. Model both lost data and lost ACKs in
[deterministic tests](testing.md).

## Security and compatibility

Early experiments assume observable and forgeable plaintext. Use synthetic
payloads. A later decision must address threats, authenticated encryption,
key provisioning, nonce management and replay handling using reviewed
primitives. Meshtastic and LoRaWAN interoperability are outside this draft.
