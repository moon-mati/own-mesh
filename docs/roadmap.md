# Roadmap

The IDs below track planned work. GitHub assigns PR numbers independently.
The [validation index](validation/README.md) tracks recorded results.

| ID | Branch or base | State | Deliverable and acceptance evidence |
| --- | --- | --- | --- |
| 00 | `main` | Complete | Manifest-only commit, Zephyr v4.4.2 checkout, `dev` branch and upstream [compile baseline](validation/0001-hello-world.md). |
| 01 | `docs/project-foundation` | Complete | Scope, contribution rules, license, design drafts, decision records, verified links and validation boundaries. |
| 02 | `feature/lora-p2p` | Both roles built, one-way RX reported | [Counter sample](../samples/lora_p2p/README.md) with [TX and RX builds](validation/0003-lora-rf-config.md). [Paired logs in both directions](validation/0004-lora-bench.md) remain pending for F1. |
| 03 | `feature/packet-codec` | Planned | Settle the v1 layout in an ADR. Test golden bytes, round trips, malformed input and boundaries. |
| 04 | `ci/build-and-test` | Planned | Automate pinned target builds and host tests. Record actual GitHub Actions results. |
| 05 | `feature/mesh-runtime` | Planned | Add a bounded runtime, API, fake radio and Zephyr backend. Exercise lifecycle, overflow and direct exchange. |
| 06 | `feature/duplicate-cache` | Planned | Specify identity, capacity and expiry. Test collisions, duplicates and eviction. |
| 07 | `feature/managed-flooding` | Planned | Test hop limits, jitter, loops and duplicate suppression in simulation. Track physical three-node evidence separately. |
| 08 | `feature/reliable-unicast` | Planned | Exercise lost packets and ACKs, retry limits, backoff and duplicate handling. |
| 09 | `feature/telemetry-sample` | Planned | Build a reproducible example with documented sensor values and units. |
| 10 | `test/rf-and-power` | Planned | Publish repeatable range, delivery, timing and JS220 measurements with sanitized logs. |
| 11 | `feature/security` | Conditional on resources | Review threats and authenticated transport. Test keys, nonces and replay handling. |
| 12 | `docs/release-1` | Planned | Review portability, remaining risks and evidence. Prepare release notes for the verified scope. |

## Release criteria

- **v0.1.0** — Direct messaging and codec with passing CI. Publish the
  two-board result or explicitly label the release hardware-unvalidated.
- **v0.2.0** — Demonstrate bounded forwarding and duplicate suppression with
  deterministic simulation. State physical relay status independently.
- **v0.3.0** — Demonstrate reliable unicast behavior under modeled loss and
  provide a reproducible telemetry sample.
- **Later releases** — Use measured RF, energy and memory costs to revisit
  design limits. A production v1.0.0 requires documented robustness,
  compatibility, licensing, security and hardware review.

Milestones depend on [acceptance evidence](requirements.md) and carry no
calendar commitments.
