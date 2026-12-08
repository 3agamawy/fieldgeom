---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 144"
location: "L1169"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_144
---

# Never fail silently is enforced by construction: an importer produces data or a Diagnostic for every entity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> - **Every change is a command.** The UI, a Python script and the service all send the same
>   commands. Nothing reaches into the model directly.

Open in VS Code: [docs/ARCHITECTURE.md:1169](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1169)
<!-- context:end -->

## Connections
- [[CensusEntry]] - `implements` [INFERRED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_144