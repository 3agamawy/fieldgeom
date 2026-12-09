---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L1459"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Deliberately left open (section 16)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.5 Where the GPU runs for customers (not decided)
> | Option | What the customer needs | Where their CAD files are | Cost, in outline | Main drawback |
> |---|---|---|---|---|
> | B. Hosted: our servers with GPUs, the customer uses only a browser | nothing but a browser | uploaded to us, stored per customer, visible to their users and, technically, to whoever operates the servers | we pay for GPU time. Indicative on-demand prices, from third-party trackers of AWS's list in late 2026 and not from AWS itself (links in `OPEN_QUESTIONS.md`): about $0.53 per hour for an instan …

Open in VS Code: [docs/ARCHITECTURE.md:1459](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1459)
<!-- context:end -->

## Connections
- [[A2 which CAD systems and STEP exporters do the customers use]] - `references` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `references` [EXTRACTED]
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [EXTRACTED]
- [[C5 matching faces between two exports of the same part]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `references` [INFERRED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `references` [INFERRED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168