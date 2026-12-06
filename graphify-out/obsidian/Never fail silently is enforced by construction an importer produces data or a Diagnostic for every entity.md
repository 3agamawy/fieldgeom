---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Diagnostic Severity"
location: "L1140"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Diagnostic_Severity
---

# Never fail silently is enforced by construction: an importer produces data or a Diagnostic for every entity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.5 Importers, exporters and diagnostics
> - **Never fail silently** is enforced by construction. An importer has no way to skip an entity
>   without either producing data for it or adding a `Diagnostic`. The census counts every entity
>   type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
>   investigation.

Open in VS Code: [docs/ARCHITECTURE.md:1210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1210)
<!-- context:end -->

## Connections
- [[CensusEntry]] - `implements` [INFERRED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Diagnostic_Severity