---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Fixture Part Writers"
location: "L130"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Fixture_Part_Writers
---

# R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trus …

Open in VS Code: [docs/DECISIONS.md:130](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:130)
<!-- context:end -->

## Connections
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - `semantically_similar_to` [INFERRED]
- [[extent_of()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Fixture_Part_Writers