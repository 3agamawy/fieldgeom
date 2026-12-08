---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 133"
location: "L109"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Process decisions (P1 to P9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:109](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:109)
<!-- context:end -->

## Connections
- [[Process P1 reference papers only from the brief's links and legitimate open copies]] - `references` [EXTRACTED]
- [[Process P2 the git author identity is set for this repository only]] - `references` [EXTRACTED]
- [[Process P3 legal and patent observations are reported in chat only]] - `references` [EXTRACTED]
- [[Process P4 sample CAD files from outside our generator stay in samples, which git ignores]] - `references` [EXTRACTED]
- [[Process P5 each plan item gets a spec with pass criteria before it starts and a report with measured numbers when it ends]] - `references` [EXTRACTED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `references` [EXTRACTED]
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - `references` [EXTRACTED]
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - `references` [EXTRACTED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133