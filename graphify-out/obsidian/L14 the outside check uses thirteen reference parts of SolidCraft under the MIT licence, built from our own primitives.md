---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 218"
location: "L196"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_218
---

# L14: the outside check uses thirteen reference parts of SolidCraft under the MIT licence, built from our own primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses …

Open in VS Code: [docs/DECISIONS.md:196](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:196)
<!-- context:end -->

## Connections
- [[SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered]] - `references` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[U21 pass criteria 23 to 29 confirmed on 2026-12-05]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_218