# ADR 0001 — Use upstream Zephyr in a dedicated west workspace

**Status:** Accepted for the foundation.

## Context

The initial target has upstream board support. A public checkout must resolve
the same RTOS revision independently of any vendor or private workspace.

## Decision

Use Own Mesh as the west manifest repository. Pin upstream Zephyr
to `v4.4.2` and import its manifest. Keep the standard project selection until
radio and testing dependencies are known. Use the board definitions and
drivers from that revision first. Review pin changes explicitly.

## Alternatives

Tracking a moving branch makes build comparisons harder. A vendor SDK ties
the workspace to an additional release cycle. Maintaining a local port adds
driver and board maintenance work.

## Consequences

Contributors need space for the upstream modules and a compatible SDK.
The [first build](../validation/0001-hello-world.md) establishes the toolchain
baseline. The point-to-point experiment must still verify driver behavior.
Future consumers should avoid recursively importing this workspace twice.
