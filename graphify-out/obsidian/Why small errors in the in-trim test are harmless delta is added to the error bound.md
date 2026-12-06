---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L354"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Why small errors in the in-trim test are harmless: delta is added to the error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> **Why small errors here are harmless (my own argument).** Suppose the test can be wrong only for
> points within a distance `delta` of the face's boundary. A foot point wrongly accepted is then
> within `delta` of a real boundary point, so the result is at most `delta` too small. A foot point
> wrongly rejected is within `delta` of a boundary point that the boundary term does find, so the
> result is at most `delta` too large. So `delta` is added to the error bound, and no decision near
> the boundary has to be exact. `delta` is the computed width of the undecided band, plus the file's
> tolerance where the boundary itself is uncertain (section 4.5).

Open in VS Code: [docs/ARCHITECTURE.md:354](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:354)
<!-- context:end -->

## Connections
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - `conceptually_related_to` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity