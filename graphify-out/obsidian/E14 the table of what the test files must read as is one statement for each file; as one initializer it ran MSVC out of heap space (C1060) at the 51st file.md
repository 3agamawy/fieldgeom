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
> | E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |

Open in VS Code: [docs/DECISIONS.md:216](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:216)
<!-- context:end -->

## Connections
- [[gen_step_fixtures.py]] - `rationale_for` [INFERRED]
- [[reader_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Diagnostics_Test_Helpers