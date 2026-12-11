---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 84"
location: "L127"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_84
---

# R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One fault gives one message at the place to look

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Process**
>
> | # | Decision | Why |
> |---|---|---|
> | P1 | **Reference papers were taken only from the brief's links and legitimate open copies.** A suggestion made during the work to use a shadow library was not followed, because the brief rules it out | Brief section 11 |
> | P2 | **Git author identity is set for this repository only** | No global identity existed and commits need one. Nothing global was changed |
> | P3 | **Legal and patent observations are reported in chat only** | Brief section 7 |
> | P4 | **Sample CAD files from anywhere but our own generator stay in `samples/`, which git ignores, and their terms are checked before use** | Brief section 7. Customer files may be confidential |
> | P5 | **Each plan item gets a spec with pass criteria in plain language before it starts, and a report with every measured number when it ends** | Brief sections 5 and 8 |
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …
> | P7 | **The exchange-file syntax follows the grammar of the format's third edition as found in a publicly hosted committee draft (ISO TC 184/SC 4/WG 11 N304). Facts were taken, no text.** Two consequences that are easy to get wrong: line breaks are not significant anywhere, even inside a token, and print-control directives may sit inside strings | The draft is not the published standard. Differen …
> | P8 | **Assembly placement follows the PDM Schema Usage Guide, release 4.3 (public at the implementor forum's site): `rep_1` and `transform_item_1` belong to the component, `rep_2` and `transform_item_2` to the assembly, and the transform takes item 1 onto item 2.** The reader also checks which representation each placement is a member of, and reports files that have them the other way round | Th …
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …
>

Open in VS Code: [docs/DECISIONS.md:127](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:127)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[Diagnostics]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_84