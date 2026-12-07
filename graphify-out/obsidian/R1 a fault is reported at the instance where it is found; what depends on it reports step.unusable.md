---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 11"
location: "L127"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_11
---

# R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One fault gives one message at the place to look

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …

Open in VS Code: [docs/DECISIONS.md:127](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:127)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[Diagnostics]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_11