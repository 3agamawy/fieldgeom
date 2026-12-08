---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 173"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_173
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E1 | **Such an edge is held as Bezier pieces whose control points are small boxes round the exact ones** (`brep/bezier.h`). Nothing is fitted and nothing is replaced by a polyline | The pieces say exactly what the file's numbers say, so the edge adds no error of its own. The nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed with certainty | Medium |

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_173