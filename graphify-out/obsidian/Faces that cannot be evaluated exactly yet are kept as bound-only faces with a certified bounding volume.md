---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L453"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A model with a few unsupported faces loads and says unknown only near them

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> As built: six fixed directions are tried in turn, and a ray is given up when it touches a surface,
> when the in-trim test cannot decide, or when it crosses a face's surface within `4 x tau` of that
> face's edges (section 4.5), on the face or just beside it. In a file with gaps two faces may
> disagree about where their common edge runs, so a ray that close to it may go through both or
> through neither. When all six are given up there is no answer from rays. What is not covered: a
> ray that runs almost along a face of a file with large gaps can cross the surface farther from the
> edge than `4 x tau` and still pass through the gap (`OPEN_QUESTIONS.md`).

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

#graphify/rationale #graphify/EXTRACTED #community/Community_168