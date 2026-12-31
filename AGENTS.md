# Agent instructions for Own Mesh

Own Mesh is an independent open-source project for low-rate LoRa mesh
networking on Zephyr. Read [the project overview](README.md) and the
[roadmap](docs/roadmap.md) before starting work. Limit changes to the assigned
task. Roadmap entries describe future work.

## Workspace and Git

- Inspect the branch, base, status, existing edits and relevant documents first.
  Preserve user changes. Use a dedicated branch from current `dev` for each
  development task. Follow [CONTRIBUTING.md](CONTRIBUTING.md).
- Target `dev` for development PRs. Reserve `dev` to `main` for releases.
  Obtain explicit authorization for each commit, push, PR creation, merge,
  branch deletion, force-push or repository settings change.
- Inspect [west.yml](west.yml) and the pinned Zephyr sources before choosing
  APIs. Keep the manifest, SDK, global environment and other workspaces intact
  unless the task explicitly authorizes changes.
- Use English for public content, code, comments and commit messages.
  Respond in the user's preferred language. Exclude private assets, employer
  code, credentials, build products and sensitive logs.

## Implementation constraints for future PRs

- Follow Zephyr C conventions. Keep samples, protocol logic, runtime and
  radio adapters separate. Prefer upstream LoRa drivers and Devicetree.
  A custom driver requires separate justification.
- Use fixed bounds, one radio owner and short ISR callbacks. Document buffer
  lifetime, context, queue saturation, timeout and error handling. Require an
  ADR for heap use after initialization.
- Serialize fixed-width fields explicitly. Validate lengths, versions, flags
  and values before payload access. Never transmit native C structures.
- Review new dependencies and security mechanisms before adoption.
  Treat plaintext as experimental. Make interoperability claims only with
  evidence. Check the hardware variant, local RF rules and antenna before TX.

## Validation and delivery

- Start with the narrowest relevant check. Use Ztest and Twister on
  `native_sim` for protocol behavior, deterministic radio, clock and random
  inputs for simulations, and `adafruit_feather_m0_lora` for target builds.
- Follow [testing.md](docs/testing.md). Keep inspection, simulation, builds and
  physical results distinct. Cite artifact-derived memory data. Identify
  reported results, unexecuted checks and blockers explicitly.
- Keep sample instructions and Doxygen current. Write decisions as ADRs and
  diagrams in Mermaid. Check local links and review the full diff.
- Deliver changed files and rationale, commands, exit statuses, configuration,
  outcomes, pending work, a suggested Conventional Commit and PR title/body.
  Claim only checks supported by evidence.
