---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Exchange-File Records"
location: "L1227"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.2 Rendering, picking and what the browser computes
>
> The browser draws. It does not compute geometry.

Open in VS Code: [docs/ARCHITECTURE.md:1289](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1289)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Exchange-File_Records