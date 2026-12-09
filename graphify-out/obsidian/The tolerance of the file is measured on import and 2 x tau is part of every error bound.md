---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 204"
location: "L430"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_204
---

# The tolerance of the file is measured on import and 2 x tau is part of every error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A STEP file describes each boundary curve three times, and the three agree only to the exporter's tolerance

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> Why this carries over from triangles to curved faces (my own argument, to be tested): whether `p`
> is inside depends only on the tangent planes of the faces at `q`, because the straight segment from
> `q` to `p` meets no other part of the boundary. The curved faces can therefore be replaced by their
> tangent planes at `q`, which is the triangle case.

Open in VS Code: [docs/ARCHITECTURE.md:430](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:430)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `references` [INFERRED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `semantically_similar_to` [INFERRED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_204