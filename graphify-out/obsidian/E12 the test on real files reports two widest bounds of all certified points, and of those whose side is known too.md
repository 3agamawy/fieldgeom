---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 137"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_137
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E4 | **A crossing of a path with such an edge counts only when it is certain**: one simple root, strictly inside a piece. Places that are not certain are settled by the ends of the stretch (the parity of all crossings is the parity the two ends give), or the path answers "cannot tell" and another path is tried | The in-trim test counts crossings. A crossing counted wrongly is a confident wrong a …

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_137