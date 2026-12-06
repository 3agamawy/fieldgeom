---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1175"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# The web application (section 13)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 8. **An imported solid is one leaf, a "face set".** Its value is the exact distance to the nearest
>    point of its faces, found directly on the trimmed analytic surfaces. It is not converted to a
>    Boolean expression and not tessellated (section 4).
> 9. **The sign comes from the nearest face, edge or vertex**, using the topology that STEP states
>    explicitly. A second, independent method checks it in the tests and takes over at the few
>    features where the first cannot decide (section 4.4).
> 10. **The tolerance of the file is measured on import and is part of every error bound**
>     (section 4.5).
> 11. **A face the engine cannot evaluate exactly yet is kept as a "bound-only" face. Nothing is
>     dropped.** Results that could depend on such a face say so (section 4.6).
> 12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
>     is a command, and undo is a walk back through immutable revisions (section 12).
> 13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
>     React and three.js. All proposed dependencies are permissively licensed (section 13).
> 14. **Where the GPU runs for customers stays open.** Four options are laid out and the engine does
>     not depend on the choice (section 13.5).

Open in VS Code: [docs/ARCHITECTURE.md:77](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:77)
<!-- context:end -->

## Connections
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - `references` [EXTRACTED]
- [[Platform a web application; the service runs locally in Phase 1]] - `references` [INFERRED]
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [EXTRACTED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [EXTRACTED]
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping