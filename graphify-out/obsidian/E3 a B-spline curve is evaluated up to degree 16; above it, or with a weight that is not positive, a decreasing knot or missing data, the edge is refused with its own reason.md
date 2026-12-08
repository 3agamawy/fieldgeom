---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L205"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_167
---

# E3: a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |

Open in VS Code: [docs/DECISIONS.md:205](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:205)
<!-- context:end -->

## Connections
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167