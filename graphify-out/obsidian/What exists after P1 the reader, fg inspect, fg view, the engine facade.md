---
source_file: "docs/reports/P1.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L6"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Step_1_Commands_and_Report
---

# What exists after P1: the reader, fg inspect, fg view, the engine facade

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP1|docs/reports/P1.md]] › P1 report: STEP reader, `fg inspect`, `fg view`
> **What exists**
>
> - The reader (`src/step`): exchange file, units, geometry, topology, assemblies, census, diagnostics.
> - The report (`fg inspect <file> [--json]`): file, units and conversion, counts, bounding box in mm
>   per solid and in total, measured tolerance, assembly tree, census, what was not converted.
> - The view (`fg view <file>...`): one self-contained page per model under `out/view/`, with an index.
> - The engine facade (`fg::api::Engine`): an import is a job with progress and cancel. The tool and the
>   tests read models through it.
>

Open in VS Code: [docs/reports/P1.md:6](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md:6)
<!-- context:end -->

## Connections
- [[Engine]] - `references` [INFERRED]
- [[inspect()]] - `references` [INFERRED]
- [[reader.cpp]] - `references` [INFERRED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[view()]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Step_1_Commands_and_Report