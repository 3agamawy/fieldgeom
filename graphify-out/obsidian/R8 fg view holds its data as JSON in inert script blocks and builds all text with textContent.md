---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "View Page Builder"
location: "L133"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/View_Page_Builder
---

# R8: fg view holds its data as JSON in inert script blocks and builds all text with textContent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A name inside an uploaded file must not be able to run as script

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:133](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:133)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - `semantically_similar_to` [INFERRED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [INFERRED]
- [[view_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/View_Page_Builder