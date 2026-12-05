---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Format Sources and Process"
location: "L108"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# Process decisions (P1 to P9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:108](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:108)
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

#graphify/concept #graphify/EXTRACTED #community/Format_Sources_and_Process