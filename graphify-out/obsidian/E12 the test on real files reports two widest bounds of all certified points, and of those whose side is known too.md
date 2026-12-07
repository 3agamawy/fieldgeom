---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 104"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_104
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E11 | **The tolerance of a solid stays one number.** Every answer within about four times that of the surface is a band round zero, everywhere on the solid | Kept as built in 2a. Measured on public files: one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm. A tolerance for each edge would keep it local. Not built | Medium |

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_104