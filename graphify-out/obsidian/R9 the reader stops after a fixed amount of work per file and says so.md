---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L135"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_133
---

# R9: the reader stops after a fixed amount of work per file and says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A small hostile file can otherwise ask for unbounded work

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P8 | **Assembly placement follows the PDM Schema Usage Guide, release 4.3 (public at the implementor forum's site): `rep_1` and `transform_item_1` belong to the component, `rep_2` and `transform_item_2` to the assembly, and the transform takes item 1 onto item 2.** The reader also checks which representation each placement is a member of, and reports files that have them the other way round | Th …

Open in VS Code: [docs/DECISIONS.md:135](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:135)
<!-- context:end -->

## Connections
- [[ImportOptions]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_133