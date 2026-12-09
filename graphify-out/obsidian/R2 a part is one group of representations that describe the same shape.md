---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 144"
location: "L128"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_144
---

# R2: a part is one group of representations that describe the same shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Both assembly mechanisms give the same tree

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trus …

Open in VS Code: [docs/DECISIONS.md:140](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:140)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_144