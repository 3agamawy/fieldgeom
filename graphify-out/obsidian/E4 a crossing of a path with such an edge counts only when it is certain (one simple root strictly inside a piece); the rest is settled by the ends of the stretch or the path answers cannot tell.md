---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 250"
location: "L206"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_250
---

# E4: a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers "cannot tell"

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |

Open in VS Code: [docs/DECISIONS.md:206](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:206)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[P2 criterion 31, in-trim a surface point is on the right side of such an edge; cannot tell is allowed, a confident wrong answer fails]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_250