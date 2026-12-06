---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L1252"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.4 Where customer CAD files are stored and who can see them
> For the other ways of running it, the answer depends on the option chosen in section 13.5, and the
> table there states it for each. The design constraint is the same in all of them: storage sits
> behind one interface (a local folder now, an object store later), every request carries who is
> asking and for which customer, and those two facts are checked in one place.
>

Open in VS Code: [docs/ARCHITECTURE.md:1259](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1259)
<!-- context:end -->

## Connections
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `semantically_similar_to` [INFERRED]
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [EXTRACTED]
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `conceptually_related_to` [INFERRED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers is not decided]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan