---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Python Bindings Plan"
location: "L57"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Python_Bindings_Plan
---

# Around it: the facade grows to import, compile, evaluate; Python bindings; fg probe

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built
> **2.3 Around it**
>
> - The engine facade grows from "import" to "import, compile, evaluate", still through jobs.
> - **Python bindings** (nanobind): load a file, evaluate batches as NumPy arrays, read diagnostics.
>   This needs nanobind, NumPy and pytest in the project's own `.venv`, as `docs/ENVIRONMENT.md`
>   already says. Nothing is installed system-wide.
> - `fg probe <file> x y z` in the command-line tool.
>

Open in VS Code: [docs/specs/P2.md:57](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:57)
<!-- context:end -->

## Connections
- [[B3 Python packages for P2 go into the project's own .venv]] - `references` [INFERRED]
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - `references` [INFERRED]
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Python_Bindings_Plan