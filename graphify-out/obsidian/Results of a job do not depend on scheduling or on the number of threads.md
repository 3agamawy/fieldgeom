---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 88"
location: "L1080"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_88
---

# Results of a job do not depend on scheduling or on the number of threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 10. Queries
> | Query | Needs | Method | First used |
> |---|---|---|---|
> | Probe (value, bound, face at a point) | `eval` | direct | P2, P4 click-to-probe |
> | Closest point | exact distance | witness check, then branch-and-bound | P2 |
> | Ray cast, picking | lower bounds are enough to step safely; the hit itself is on the exact zero set | sphere tracing over the cache (Hart 1996) | P4 |
> | Slice | `eval` on a grid | batch evaluation | P4 cross-sections |
> | Deviation | exact distance at given points | certified tier; bound-only results are reported as such | P4, STEP against STL |
> | Sphere cast, probe contact (CMM) | exact distance near convex edges | sphere cast, then the certified tier at the contact | Q5 |
> | Collision, clearance | outside lower bounds only | branch-and-bound over boxes covering the moving body, using `range` | C3 |
> | Thickness | inside distance | exact for stock and for imported solids | C3 |
> | Engagement | volume enclosure and the engaged region of the tool surface | interval subdivision of space and of the tool surface (the surface map because force models consume it, Bank 2026) | C3 |
> | Mass properties | volume and moment enclosures | interval subdivision: cells certainly inside are integrated exactly, boundary cells are split until the enclosure is narrower than the tolerance | M7 |

Open in VS Code: [docs/ARCHITECTURE.md:1081](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1081)
<!-- context:end -->

## Connections
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_88