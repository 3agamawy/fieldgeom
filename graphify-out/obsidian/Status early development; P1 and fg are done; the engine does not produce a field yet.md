---
source_file: "README.md"
type: "concept"
community: "Community 24"
location: "L13"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_24
---

# Status: early development; P1 and fg are done; the engine does not produce a field yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Status:** early development, on the CPU. Steps 1 and 2 of Phase 1 are done. The engine reads a
> STEP file (P1), turns each solid into a distance field with a certified error bound, and answers
> queries on it: `fg probe` at any point, slices in `fg view`. Parts can also be written directly as
> fields, in the engine's own shape file, with named parameters and features that check themselves.
> Faces on B-spline surfaces are not converted yet (P5), and nothing runs on the GPU yet (P3).

Open in VS Code: [README.md:13](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:13)
<!-- context:end -->

## Connections
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_24