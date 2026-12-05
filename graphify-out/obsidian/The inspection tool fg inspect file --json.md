---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Inspect Report Contract"
location: "L81"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Inspect_Report_Contract
---

# The inspection tool: fg inspect <file> [--json]

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 2. What gets built
> **2.4 The inspection tool**
>
> `fg inspect <file>` prints, and with `--json` writes in a fixed machine-readable form:
>
> - the schema, the writing system and its version as the file states them, the units, the stated
>   and measured tolerance;
> - parts, solids and the assembly tree;
> - faces by surface kind and edges by curve kind, per solid and in total;
> - per solid: closed or not, genus, counts of vertices, edges, faces and loops;
> - the census: every entity type in the file, how many, and how it was treated;
> - every diagnostic: severity, code, entity id, type, line, message and effect.
>
> The JSON form is what the tests compare against, and later what the UI shows.
>

Open in VS Code: [docs/specs/P1.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:81)
<!-- context:end -->

## Connections
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - `references` [INFERRED]
- [[inspect()]] - `implements` [EXTRACTED]
- [[report_json()]] - `implements` [INFERRED]
- [[report_text()]] - `implements` [INFERRED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Inspect_Report_Contract