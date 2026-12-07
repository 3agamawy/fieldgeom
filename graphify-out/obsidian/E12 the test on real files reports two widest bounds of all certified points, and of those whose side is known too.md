---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 48"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_48
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E10 | **`brep.gap` says between which two entities the widest gap is** | A solid's tolerance is its widest gap. In real files that is often one fitted curve that misses its surface, and the file's line numbers show which | Cheap |

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_48