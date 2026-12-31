# ADR 0002 — Evaluate managed flooding for the first relay

**Status:** Proposed for step 07.

## Context

The first two boards can establish a direct link. Multi-hop delivery needs
a relay. Persistent route state competes with payload buffers for 32 KiB RAM,
and excessive retransmissions consume airtime.

## Proposed decision

Use a bounded cache keyed by the original source and packet ID. Decrement
the hop limit on relay, add bounded jitter and cancel redundant queued relays
when possible. Keep the receive path open between transmissions.

## Alternatives

Direct-only exchange is sufficient for the initial sample. Unrestricted
rebroadcast can amplify loops. Route discovery can reduce repeated traffic
at the cost of control messages, expiry rules and extra state.

## Consequences and review

Managed flooding can generate multiple transmissions per message. Cache
eviction can admit duplicates under load. Before acceptance, compare delivery
and transmission counts in line, loop and dense simulated topologies. Document
cache sizing, timing and the zero-hop rule in the [protocol](../protocol.md).
Require a controlled three-board trial for a physical relay claim.
