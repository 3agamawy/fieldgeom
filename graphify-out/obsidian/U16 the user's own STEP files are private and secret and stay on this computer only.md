---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Explainer Pages"
location: "L27"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# U16: the user's own STEP files are private and secret and stay on this computer only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Nothing about the parts is written into the repository

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Decided by you
> | # | Decision |
> |---|---|
> | U16 | **Your own STEP files are private and secret, 2026-12-04.** They are kept on this computer only: never committed, never pushed, never sent to a service. The same holds for what is made from them (reports, view pages, pictures). Nothing about the parts is written into this repository: no file names, sizes, shapes, counts or writing system |

Open in VS Code: [docs/DECISIONS.md:27](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:27)
<!-- context:end -->

## Connections
- [[A1 one more real STEP file is wanted, a part with freeform surfaces]] - `references` [EXTRACTED]
- [[A2 which CAD systems and STEP exporters do the customers use]] - `references` [EXTRACTED]
- [[CLAUDE]] - `references` [EXTRACTED]
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[Decisions made by the user (U1 to U17)]] - `references` [EXTRACTED]
- [[F15 the test on real files prints one line per folder under samples, never a line per file]] - `references` [EXTRACTED]
- [[Process P4 sample CAD files from outside our generator stay in samples, which git ignores]] - `conceptually_related_to` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages