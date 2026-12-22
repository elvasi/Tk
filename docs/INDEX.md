# Tk documentation index

Start here. This index separates current documentation from design
notes and historical per-version records, so an old checkpoint note
is never mistaken for the present state.

## Current

- [README](../README.md) — project overview, honest status, quick start
- [CHANGELOG](../CHANGELOG.md) — pointer to the checkpoint history
- [HISTORY](HISTORY.md) — checkpoint-by-checkpoint history index
- [STATUS](STATUS.md) — what works today
- [PROGRESS](PROGRESS.md) — colour-coded progress table
- [GETTING_STARTED](GETTING_STARTED.md) — first program and builds
- [SCRIPTING](SCRIPTING.md) — script mode guide
- [RELEASING](RELEASING.md) — release pack and manual publishing steps
- [AI_GUIDE](AI_GUIDE.md) — compact reference for AI readers/writers

All current top-level documents (32 files including this index):

- [AI_GUIDE.md](AI_GUIDE.md) — Tk — AI quick reference
- [ANDROID.md](ANDROID.md) — Android target — stage 2 (PIE output)
- [ARM64.md](ARM64.md) — ARM64 target — stage 5
- [AUDIT.md](AUDIT.md) — Tk deep audit — v0.9.153 (2026-12-21)
- [BENCHMARKS.md](BENCHMARKS.md) — Tk benchmarks — first measured proof (2026-12-21)
- [BUG-REPORT-v0.9.104.md](BUG-REPORT-v0.9.104.md) — RESOLVED — historical bug report (v0.9.104)
- [CONSOLES.md](CONSOLES.md) — Consoles — stage 1 design (Xbox, PlayStation, Nintendo)
- [GETTING_STARTED.md](GETTING_STARTED.md) — Getting started with Tk
- [GRAMMAR.md](GRAMMAR.md) — Tk grammar status
- [HISTORY.md](HISTORY.md) — Tk history
- [INDEPENDENCE_AUDIT.md](INDEPENDENCE_AUDIT.md) — Tk Compiler Independence Audit
- [KEYWORDS.md](KEYWORDS.md) — Tk keyword registry
- [LEXER_CORE-v0.9.8.md](LEXER_CORE-v0.9.8.md) — Tk v0.9.8 — Lexer core foundation
- [LINGUIST.md](LINGUIST.md) — Getting GitHub to recognise Tk
- [MEMORY.md](MEMORY.md) — Tk memory model
- [NATIVE_BACKEND.md](NATIVE_BACKEND.md) — Tk native executable backend
- [NETWORKING.md](NETWORKING.md) — Networking in Tk
- [PARSER_MODEL-v0.9.15.md](PARSER_MODEL-v0.9.15.md) — Expression Parser Control Model v1
- [PERFORMANCE-v0.9.4.md](PERFORMANCE-v0.9.4.md) — Tk v0.9.4 performance methodology
- [PROGRESS.md](PROGRESS.md) — Tk progress — v0.9.165
- [RELEASING.md](RELEASING.md) — Releasing Tk
- [SCRIPTING.md](SCRIPTING.md) — Tk scripting guide
- [SELF_HOSTING-v0.9.99.md](SELF_HOSTING-v0.9.99.md) — Tk v0.9.99 — independent compiler groundwork
- [SELF_HOSTING_PROGRESS.md](SELF_HOSTING_PROGRESS.md) — Tk self-hosting progress
- [STATUS.md](STATUS.md) — Tk project status
- [TKS_FORMAT.md](TKS_FORMAT.md) — TKS — Tk Status Format v1
- [TOKEN_MODEL.md](TOKEN_MODEL.md) — Tk Token Model v1
- [TYPE_LAYOUT-v0.9.26.md](TYPE_LAYOUT-v0.9.26.md) — Tk v0.9.26 — Canonical Type Descriptor and Layout ABI
- [V1.0-RELEASE-GATE.md](V1.0-RELEASE-GATE.md) — Tk 1.0.0 Release Gate
- [VISION.md](VISION.md) — Tk vision
- [WINDOWS-UCRT64.md](WINDOWS-UCRT64.md) — Building and running Tk on Windows (MSYS2 UCRT64)
- [INDEX.md](INDEX.md) — this file

A few top-level files carry a version in the name
(`BUG-REPORT-v0.9.104.md`, `LEXER_CORE-v0.9.8.md`,
`PARSER_MODEL-v0.9.15.md`, `PERFORMANCE-v0.9.4.md`,
`SELF_HOSTING-v0.9.99.md`, `TYPE_LAYOUT-v0.9.26.md`). They are kept
in place as dated design/audit records; where they disagree with
STATUS, PROGRESS or the README, the newer file wins.

## Design notes

`docs/design/` holds design proposals and plans. They describe
intent, not necessarily shipped behaviour:

- [BOOTSTRAP_EXIT.md](design/BOOTSTRAP_EXIT.md) — Tk Bootstrap Exit Plan
- [COMPACT_CLI.md](design/COMPACT_CLI.md) — Tk v0.8.5 — compact CLI
- [COMPACT_VOCAB.md](design/COMPACT_VOCAB.md) — Tk v0.8.5 — compact vocabulary
- [CORE_FEATURES-v1.0.md](design/CORE_FEATURES-v1.0.md) — Tk v1.0 Core Feature Design Targets
- [CORE_RUNTIME_SPEC.md](design/CORE_RUNTIME_SPEC.md) — Tk v0.9.1 — Core Runtime Specification
- [IMPLEMENTATION_RULES.md](design/IMPLEMENTATION_RULES.md) — Tk Implementation Rules
- [MODEL_DECISIONS.md](design/MODEL_DECISIONS.md) — Tk language model decisions
- [PERFORMANCE.md](design/PERFORMANCE.md) — Tk performance and resource-efficiency design
- [PLATFORM_ARCHITECTURE.md](design/PLATFORM_ARCHITECTURE.md) — Tk Platform Architecture — v0.9.2
- [ROADMAP.md](design/ROADMAP.md) — Tk engineering roadmap after v0.7
- [SCRIPTING_MODEL.md](design/SCRIPTING_MODEL.md) — Tk scripting model (design proposal)
- [TYPE_REGISTRY-v1.0.md](design/TYPE_REGISTRY-v1.0.md) — Tk 1.0 Type Registry Contract (v0.9.27–v0.9.28)
- [V1.0.0_PLAN.md](design/V1.0.0_PLAN.md) — Tk v1.0.0 development plan
- [VOCABULARY.md](design/VOCABULARY.md) — Tk v0.8 language design — canonical vocabulary

## Archive (historical)

`docs/archive/` holds 100 per-version CHANGELOG, RELEASE and
STATUS records. They are history: do not edit them to match the
present, and do not treat them as current documentation. The
checkpoint summary is [HISTORY](HISTORY.md); the top-level
[CHANGELOG](../CHANGELOG.md) points there.

- [CHANGELOG-v0.8.1.md](archive/CHANGELOG-v0.8.1.md)
- [CHANGELOG-v0.8.2.md](archive/CHANGELOG-v0.8.2.md)
- [CHANGELOG-v0.8.3.md](archive/CHANGELOG-v0.8.3.md)
- [CHANGELOG-v0.8.4.md](archive/CHANGELOG-v0.8.4.md)
- [CHANGELOG-v0.8.5.md](archive/CHANGELOG-v0.8.5.md)
- [CHANGELOG-v0.9.0.md](archive/CHANGELOG-v0.9.0.md)
- [CHANGELOG-v0.9.1.md](archive/CHANGELOG-v0.9.1.md)
- [CHANGELOG-v0.9.10.md](archive/CHANGELOG-v0.9.10.md)
- [CHANGELOG-v0.9.100.md](archive/CHANGELOG-v0.9.100.md)
- [CHANGELOG-v0.9.101.md](archive/CHANGELOG-v0.9.101.md)
- [CHANGELOG-v0.9.103.md](archive/CHANGELOG-v0.9.103.md)
- [CHANGELOG-v0.9.104.md](archive/CHANGELOG-v0.9.104.md)
- [CHANGELOG-v0.9.105.md](archive/CHANGELOG-v0.9.105.md)
- [CHANGELOG-v0.9.11.md](archive/CHANGELOG-v0.9.11.md)
- [CHANGELOG-v0.9.12.md](archive/CHANGELOG-v0.9.12.md)
- [CHANGELOG-v0.9.13.md](archive/CHANGELOG-v0.9.13.md)
- [CHANGELOG-v0.9.14.md](archive/CHANGELOG-v0.9.14.md)
- [CHANGELOG-v0.9.15.md](archive/CHANGELOG-v0.9.15.md)
- [CHANGELOG-v0.9.16.md](archive/CHANGELOG-v0.9.16.md)
- [CHANGELOG-v0.9.17.md](archive/CHANGELOG-v0.9.17.md)
- [CHANGELOG-v0.9.18.md](archive/CHANGELOG-v0.9.18.md)
- [CHANGELOG-v0.9.19.md](archive/CHANGELOG-v0.9.19.md)
- [CHANGELOG-v0.9.2.md](archive/CHANGELOG-v0.9.2.md)
- [CHANGELOG-v0.9.20.md](archive/CHANGELOG-v0.9.20.md)
- [CHANGELOG-v0.9.21.md](archive/CHANGELOG-v0.9.21.md)
- [CHANGELOG-v0.9.22.md](archive/CHANGELOG-v0.9.22.md)
- [CHANGELOG-v0.9.23.md](archive/CHANGELOG-v0.9.23.md)
- [CHANGELOG-v0.9.24.md](archive/CHANGELOG-v0.9.24.md)
- [CHANGELOG-v0.9.25.md](archive/CHANGELOG-v0.9.25.md)
- [CHANGELOG-v0.9.26.md](archive/CHANGELOG-v0.9.26.md)
- [CHANGELOG-v0.9.27.md](archive/CHANGELOG-v0.9.27.md)
- [CHANGELOG-v0.9.28.md](archive/CHANGELOG-v0.9.28.md)
- [CHANGELOG-v0.9.29.md](archive/CHANGELOG-v0.9.29.md)
- [CHANGELOG-v0.9.3.md](archive/CHANGELOG-v0.9.3.md)
- [CHANGELOG-v0.9.30.md](archive/CHANGELOG-v0.9.30.md)
- [CHANGELOG-v0.9.31.md](archive/CHANGELOG-v0.9.31.md)
- [CHANGELOG-v0.9.32.md](archive/CHANGELOG-v0.9.32.md)
- [CHANGELOG-v0.9.33.md](archive/CHANGELOG-v0.9.33.md)
- [CHANGELOG-v0.9.34.md](archive/CHANGELOG-v0.9.34.md)
- [CHANGELOG-v0.9.35.md](archive/CHANGELOG-v0.9.35.md)
- [CHANGELOG-v0.9.36.md](archive/CHANGELOG-v0.9.36.md)
- [CHANGELOG-v0.9.37.md](archive/CHANGELOG-v0.9.37.md)
- [CHANGELOG-v0.9.38.md](archive/CHANGELOG-v0.9.38.md)
- [CHANGELOG-v0.9.39.md](archive/CHANGELOG-v0.9.39.md)
- [CHANGELOG-v0.9.4.md](archive/CHANGELOG-v0.9.4.md)
- [CHANGELOG-v0.9.40.md](archive/CHANGELOG-v0.9.40.md)
- [CHANGELOG-v0.9.41.md](archive/CHANGELOG-v0.9.41.md)
- [CHANGELOG-v0.9.42.md](archive/CHANGELOG-v0.9.42.md)
- [CHANGELOG-v0.9.43.md](archive/CHANGELOG-v0.9.43.md)
- [CHANGELOG-v0.9.44-v0.9.45.md](archive/CHANGELOG-v0.9.44-v0.9.45.md)
- [CHANGELOG-v0.9.5.md](archive/CHANGELOG-v0.9.5.md)
- [CHANGELOG-v0.9.51.md](archive/CHANGELOG-v0.9.51.md)
- [CHANGELOG-v0.9.52.md](archive/CHANGELOG-v0.9.52.md)
- [CHANGELOG-v0.9.53.md](archive/CHANGELOG-v0.9.53.md)
- [CHANGELOG-v0.9.54.md](archive/CHANGELOG-v0.9.54.md)
- [CHANGELOG-v0.9.55.md](archive/CHANGELOG-v0.9.55.md)
- [CHANGELOG-v0.9.6.md](archive/CHANGELOG-v0.9.6.md)
- [CHANGELOG-v0.9.61-v0.9.65.md](archive/CHANGELOG-v0.9.61-v0.9.65.md)
- [CHANGELOG-v0.9.66-v0.9.70.md](archive/CHANGELOG-v0.9.66-v0.9.70.md)
- [CHANGELOG-v0.9.7.md](archive/CHANGELOG-v0.9.7.md)
- [CHANGELOG-v0.9.71-v0.9.75.md](archive/CHANGELOG-v0.9.71-v0.9.75.md)
- [CHANGELOG-v0.9.76-v0.9.80.md](archive/CHANGELOG-v0.9.76-v0.9.80.md)
- [CHANGELOG-v0.9.8.md](archive/CHANGELOG-v0.9.8.md)
- [CHANGELOG-v0.9.81-v0.9.85.md](archive/CHANGELOG-v0.9.81-v0.9.85.md)
- [CHANGELOG-v0.9.86-v0.9.90.md](archive/CHANGELOG-v0.9.86-v0.9.90.md)
- [CHANGELOG-v0.9.9.md](archive/CHANGELOG-v0.9.9.md)
- [CHANGELOG-v0.9.91-v0.9.95.md](archive/CHANGELOG-v0.9.91-v0.9.95.md)
- [CHANGELOG-v0.9.96.md](archive/CHANGELOG-v0.9.96.md)
- [CHANGELOG-v0.9.97.md](archive/CHANGELOG-v0.9.97.md)
- [CHANGELOG-v0.9.98.md](archive/CHANGELOG-v0.9.98.md)
- [CHANGELOG-v0.9.99.md](archive/CHANGELOG-v0.9.99.md)
- [RELEASE-v0.8.4.md](archive/RELEASE-v0.8.4.md)
- [RELEASE-v0.8.5.md](archive/RELEASE-v0.8.5.md)
- [RELEASE-v0.9.0.md](archive/RELEASE-v0.9.0.md)
- [RELEASE-v0.9.1.md](archive/RELEASE-v0.9.1.md)
- [RELEASE-v0.9.10.md](archive/RELEASE-v0.9.10.md)
- [RELEASE-v0.9.103.md](archive/RELEASE-v0.9.103.md)
- [RELEASE-v0.9.11.md](archive/RELEASE-v0.9.11.md)
- [RELEASE-v0.9.12.md](archive/RELEASE-v0.9.12.md)
- [RELEASE-v0.9.13.md](archive/RELEASE-v0.9.13.md)
- [RELEASE-v0.9.14.md](archive/RELEASE-v0.9.14.md)
- [RELEASE-v0.9.15.md](archive/RELEASE-v0.9.15.md)
- [RELEASE-v0.9.16.md](archive/RELEASE-v0.9.16.md)
- [RELEASE-v0.9.17.md](archive/RELEASE-v0.9.17.md)
- [RELEASE-v0.9.18.md](archive/RELEASE-v0.9.18.md)
- [RELEASE-v0.9.19.md](archive/RELEASE-v0.9.19.md)
- [RELEASE-v0.9.2.md](archive/RELEASE-v0.9.2.md)
- [RELEASE-v0.9.20.md](archive/RELEASE-v0.9.20.md)
- [RELEASE-v0.9.25.md](archive/RELEASE-v0.9.25.md)
- [RELEASE-v0.9.26.md](archive/RELEASE-v0.9.26.md)
- [RELEASE-v0.9.3.md](archive/RELEASE-v0.9.3.md)
- [RELEASE-v0.9.30.md](archive/RELEASE-v0.9.30.md)
- [RELEASE-v0.9.35.md](archive/RELEASE-v0.9.35.md)
- [RELEASE-v0.9.8.md](archive/RELEASE-v0.9.8.md)
- [RELEASE-v0.9.9.md](archive/RELEASE-v0.9.9.md)
- [STATUS-v0.9.10.md](archive/STATUS-v0.9.10.md)
- [STATUS-v0.9.11.md](archive/STATUS-v0.9.11.md)
- [STATUS-v0.9.7.md](archive/STATUS-v0.9.7.md)
- [STATUS-v0.9.8.md](archive/STATUS-v0.9.8.md)
- [STATUS-v0.9.9.md](archive/STATUS-v0.9.9.md)

## Known GitHub divergence (no deletions)

Older per-version files (`docs/CHANGELOG-v*.md`,
`docs/RELEASE-v*.md`, `docs/STATUS-v*.md`) were moved into
`docs/archive/` locally, but the copies at the top level of `docs/`
on GitHub were never deleted, because uploads so far only add and
update files. On GitHub those top-level copies are legacy
duplicates of the archive records. Read the `docs/archive/` copy,
and do not add new per-version files at the top level.
