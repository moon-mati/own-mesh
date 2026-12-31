# Contributing to Own Mesh

Start with the [roadmap](docs/roadmap.md) and [requirements](docs/requirements.md).
Pick one reviewable change. Discuss new dependencies, changes to the Zephyr
pin and protocol trade-offs before implementing them. Record significant
decisions in an [ADR](docs/adr/README.md).

When working with a coding agent, review the [agent instructions](AGENTS.md)
for workspace boundaries and approval requirements.

## Branches and reviews

Start in a clean checkout with a local `dev` branch tracking `origin/dev`.
For example, to work on the point-to-point sample once its task opens:

```sh
git switch dev
git pull --ff-only origin dev
git switch -c feature/lora-p2p
```

- Use `feature/`, `fix/`, `docs/`, `test/` or `ci/` branches. Target `dev`
  and squash short-lived PRs after review.
- Reserve `main` for validated milestones. Release PRs go from `dev` to
  `main` and preserve ancestry with a merge commit or fast-forward. Reconcile
  `dev` afterwards and tag verified releases on `main`.
- Write imperative Conventional Commits in English, such as
  `docs(protocol): clarify hop limit semantics`. Use `feat`, `fix`, `docs`,
  `test`, `refactor`, `ci` or `chore` with a meaningful scope.

## Engineering conventions

Use English for code, comments, documentation, commits and PRs. Follow Zephyr
C style and use Doxygen for public APIs. Document units, errors, buffer
ownership and callback context. Keep the protocol independent of drivers.
Review memory costs and failure behavior against the [architecture](docs/architecture.md).
Use Mermaid for technical diagrams.

Contribute only material you have the right to share under the
[project license](LICENSE). Keep proprietary code, secrets, local workspaces,
build products and sensitive logs out of the repository.

## Before requesting review

1. Review the complete file list with `git status --short`. Check tracked
   edits with `git diff --check` and staged changes with `git diff --cached --check`.
   Inspect new files as well.
2. Update affected guides and examples. Follow relative links and check
   diagram syntax. For behavior changes, add tests and run the smallest
   relevant checks in the [testing guide](docs/testing.md).
3. Fill in the [PR template](.github/pull_request_template.md). Record commands,
   exit codes, environment, observed results, trade-offs and pending checks.
   Link sanitized [evidence](docs/validation/README.md) for hardware claims.
   Mark unavailable tests explicitly.
