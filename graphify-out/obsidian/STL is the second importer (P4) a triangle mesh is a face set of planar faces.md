---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1167"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# STL is the second importer (P4): a triangle mesh is a face set of planar faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> ```cpp
> struct Command { std::string type; std::uint32_t version; Json args; };
> // examples: "project.import", "graph.set_param", "graph.add_node", "part.rename", "setup.set_wcs"
> ```

Open in VS Code: [docs/ARCHITECTURE.md:1167](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1167)
<!-- context:end -->

## Connections
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3