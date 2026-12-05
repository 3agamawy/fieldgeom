---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Open Questions and Later Items"
location: "L431"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A model with a few unsupported faces loads and says unknown only near them

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.6 Faces that cannot be evaluated exactly yet**
>
> A face is **exact-kind** when its surface, every one of its edge curves and its loop structure are
> of kinds the kernel evaluates exactly. In P2 that means the surfaces and curves of sections 4.2 and
> 4.3. Every other face is kept as a **bound-only face**: a certified bounding volume that contains
> the face, and nothing else. For a B-spline surface the volume comes from its control points. For an
> analytic surface with a B-spline edge it comes from the surface's own extent and the edge's control
> points.
>
> For a query at `p`, let `u` be the distance to the nearest exact-kind face and `l` the smallest
> distance from `p` to the bounding volume of any bound-only face.
>
> - If `l > u`, no bound-only face can be the nearest one. The result is the normal certified one.
> - Otherwise the magnitude returned is the smaller of `u` and `l`, which is still a lower bound on
>   the true distance. The sign cannot be certified, so the status is `unknown` and the error bound
>   is infinite.
>
> So a model with a few unsupported faces loads, is exact and certified everywhere those faces
> cannot matter, and says "unknown" in the regions near them. The API reports every such face with
> its STEP entity id and type, and the UI lists them and can show the affected regions. Nothing is
> dropped and nothing is guessed. P5 turns B-spline faces from bound-only into evaluated faces
> (section 4.10).
>
> Expect this on real parts before P5. A hole drilled across a cylinder, or a blend between two
> fillets, is usually exported with B-spline curves or surfaces. How often this occurs in your files
> is the first thing the P1 inspection tool will report.
>

Open in VS Code: [docs/ARCHITECTURE.md:431](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:431)
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `semantically_similar_to` [INFERRED]
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - `references` [INFERRED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What each status promises certified, bound-only, unknown]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Open_Questions_and_Later_Items