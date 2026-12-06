---
source_file: "README.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L224"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# Trying it: fg inspect and fg view on a generated test model; exit codes 0, 2 and 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Trying it**
>
> After a build, on one of the generated test models:
>
> ```powershell
> ./build/default/apps/fg.exe inspect tests/data/step/bracket.stp   # the report, as text
> ./build/default/apps/fg.exe view tests/data/step/bracket.stp      # writes out/view/bracket.stp.html
> ```
>
> Open the written page in a browser. `fg view` takes several files at once and then also writes an
> index page. `fg inspect` ends with exit code 0 when the model was read, 2 when it was read and has
> errors, and 1 when it could not be read at all.
>

Open in VS Code: [README.md:224](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:224)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[fgmain.cpp]] - `references` [INFERRED]
- [[gen_step_fixtures.py]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Brief_Phases_and_Plan