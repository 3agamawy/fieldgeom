---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 211"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_211
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_211