---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L105"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Client cli (fg executable, P1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | client | bindings (P2) | Python `fieldgeom` | ctypes and NumPy over a small C interface to the facade (`DECISIONS.md`, G34). Since step #20, first part, also `fieldgeom.shapes`: plain Python that writes a design as a shape file, with no call into the engine (G64) | api |

Open in VS Code: [docs/ARCHITECTURE.md:111](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:111)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [INFERRED]
- [[fgmain.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3