---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L205"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_133
---

# E3: a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L14 | **The outside check uses thirteen reference parts of SolidCraft under the MIT licence**, with the notice in `tests/data/oracle/NOTICE.md`. Each is built here from our own primitives; where a tool cuts through, it reaches 1 mm beyond. 100,000 points in the quick run, 1,000,000 with `FG_TEST_TIER=full` | U21 (criterion 29), and your yes to reusing these cases with their notice. A volume that …

Open in VS Code: [docs/DECISIONS.md:205](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:205)
<!-- context:end -->

## Connections
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_133