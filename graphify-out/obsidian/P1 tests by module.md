---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Fixture Shell Emission"
location: "L48"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Fixture_Shell_Emission
---

# P1 tests by module

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **P1, by module**
>
> Pass criteria: `P1.md` section 7.
>
> | Module | Tests |
> |---|---|
> | step / exchange file | every token kind; simple and complex instances; strings with every escape form; comments in every position; forward references; the header; line numbers in diagnostics |
> | step / damaged input | each damaged file gives its expected diagnostic; randomly corrupted copies of valid files never crash or hang (time limit per file) |
> | step / entities | per entity type: a minimal file, the value read, and a wrong-parameter variant that is reported |
> | step / units | mm, inch, metre; degree and radian; two unit contexts in one file |
> | brep / building | edge ranges from vertices, closed edges, orientation flags, seam edges |
> | brep / validation | each valid model passes with the expected genus; each damaged model reports the expected defect |
> | brep / tolerance | displaced-vertex and displaced-curve files report the constructed gap |
> | step / assemblies | both mechanisms, nested, shared parts; transforms against hand-computed matrices |
> | io / accounting | for every test file: instances = used + ignored by design + reported |
> | api / jobs | import reports progress that never decreases; cancel stops it and publishes nothing |
> | cli | `fg inspect --json` against stored expected reports |
> | whole | determinism across runs, thread counts and compilers |
>

Open in VS Code: [docs/specs/TEST_PLAN.md:48](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:48)
<!-- context:end -->

## Connections
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `implements` [INFERRED]
- [[cli_test.cpp]] - `implements` [INFERRED]
- [[part21_test.cpp]] - `implements` [INFERRED]
- [[reader_test.cpp]] - `implements` [INFERRED]
- [[report_test.cpp]] - `implements` [INFERRED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Fixture_Shell_Emission