---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L196"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L14: the outside check uses thirteen reference parts of SolidCraft under the MIT licence, built from our own primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …

Open in VS Code: [docs/DECISIONS.md:196](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:196)
<!-- context:end -->

## Connections
- [[SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered]] - `references` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[U21 pass criteria 23 to 29 confirmed on 2026-12-05]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31