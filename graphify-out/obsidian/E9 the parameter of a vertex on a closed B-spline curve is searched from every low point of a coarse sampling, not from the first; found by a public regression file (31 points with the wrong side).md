---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 368"
location: "L211"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_368
---

# E9: the parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first; found by a public regression file (31 points with the wrong side)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |

Open in VS Code: [docs/DECISIONS.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:211)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[tessellate.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_368