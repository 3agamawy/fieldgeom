---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L216"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Diagnostics_Test_Helpers
---

# E14: the table of what the test files must read as is one statement for each file; as one initializer it ran MSVC out of heap space (C1060) at the 51st file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E13 | **On a torus the probes are twelve fixed places and, besides, a short step to either side of the middle of every edge of the face** | Found by four public NIST files: a small patch of a rounded edge lay where from every fixed place the nearest boundary point was a corner, which says nothing, and 10 such faces stayed unevaluated. Our own fixture `torus_piece.stp` holds the case | Cheap |

Open in VS Code: [docs/DECISIONS.md:223](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:223)
<!-- context:end -->

## Connections
- [[gen_step_fixtures.py]] - `rationale_for` [INFERRED]
- [[reader_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Diagnostics_Test_Helpers