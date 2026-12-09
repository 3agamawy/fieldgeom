---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 242"
location: "L453"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_242
---

# Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A model with a few unsupported faces loads and says unknown only near them

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> **Checks at import.** A shell is accepted as closed and oriented when every edge is used exactly
> twice, once in each direction. The Euler characteristic is computed and reported. Whether the
> normals point outward is checked by evaluating the sign at a point outside the bounding box. An
> outer shell that turns out to be inside out is reported and read as the bounded solid. Void shells
> of a solid with cavities are expected to face the other way.

Open in VS Code: [docs/ARCHITECTURE.md:453](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:453)
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - `references` [EXTRACTED]
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `semantically_similar_to` [INFERRED]
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - `references` [INFERRED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What each status promises certified, bound-only, unknown]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_242