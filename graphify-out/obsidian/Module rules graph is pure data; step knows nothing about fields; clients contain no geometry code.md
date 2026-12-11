---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 3"
location: "L108"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# Module rules: graph is pure data; step knows nothing about fields; clients contain no geometry code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | product | motion (planned, Phase 2; the name is held since step #6) | `fg::motion` | a toolpath in time: velocity, acceleration, jerk and the distance along the path | process, the kernel modules |

Open in VS Code: [docs/ARCHITECTURE.md:108](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:108)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [INFERRED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `references` [INFERRED]
- [[Test layering which module may include which]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_3