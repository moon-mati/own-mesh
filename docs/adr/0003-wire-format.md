# ADR 0003 — Define an explicit bounded wire format

**Status:** Proposed. Review at step 03 before publishing v1 byte vectors.

## Context

Different compilers and targets can lay out native structures differently.
The receiver must reject truncated or oversized input using bounded storage.
Each header byte consumes airtime.

## Proposed decision

Evaluate the [16-byte header](../protocol.md) with a maximum 64-byte payload.
Serialize fields explicitly, derive payload length from the received frame
and evaluate little-endian multibyte fields. Keep identity stable across
relays and retries. Validate the entire header before dispatch.

## Alternatives

A native structure couples the wire image to alignment and endianness.
An explicit length may aid future extensions but duplicates the radio length
for the current single-frame proposal. Shorter identifiers save airtime and
increase the risk of collisions.

## Consequences and review

The 16-byte overhead is significant for small readings. Measure airtime
against the intended radio settings. Before acceptance, assign field values,
decide reset and wrap behavior, settle byte order and length limits, and
publish positive and negative golden vectors. Record compatibility rules for
later extensions.
