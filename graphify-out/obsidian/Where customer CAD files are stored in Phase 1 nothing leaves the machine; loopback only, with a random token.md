---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L1237"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.4 Where customer CAD files are stored and who can see them**
>
> In Phase 1 the service runs on the user's own machine:
>
> - An uploaded file goes from the browser to the local service and into a project folder on the
>   local disk. Nothing leaves the machine. The service makes no outgoing connections and sends no
>   usage data.
> - The service listens on the loopback address only, and requires a random token created at start,
>   so another program or web page on the same machine cannot read projects through it.
>
> For the other ways of running it, the answer depends on the option chosen in section 13.5, and the
> table there states it for each. The design constraint is the same in all of them: storage sits
> behind one interface (a local folder now, an object store later), every request carries who is
> asking and for which customer, and those two facts are checked in one place.
>

Open in VS Code: [docs/ARCHITECTURE.md:1237](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1237)
<!-- context:end -->

## Connections
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items