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
> | E12 | **The test on real files reports two widest bounds: of all certified points, and of those whose side is known too** | A point can be certified with its side open: a surface point is certainly that near, so the value is zero give or take that distance. Those bounds are distances to the part, not errors, and hid the number that matters | Cheap |

Open in VS Code: [docs/DECISIONS.md:216](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:216)
<!-- context:end -->

## Connections
- [[gen_step_fixtures.py]] - `rationale_for` [INFERRED]
- [[reader_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Diagnostics_Test_Helpers