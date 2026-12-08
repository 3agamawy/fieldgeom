---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L1404"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.4 Where customer CAD files are stored and who can see them
> - An uploaded file goes from the browser to the local service and into a project folder on the
>   local disk. Nothing leaves the machine. The service makes no outgoing connections and sends no
>   usage data.
> - The service listens on the loopback address only, and requires a random token created at start,
>   so another program or web page on the same machine cannot read projects through it.

Open in VS Code: [docs/ARCHITECTURE.md:1404](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1404)
<!-- context:end -->

## Connections
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[Shape]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_293