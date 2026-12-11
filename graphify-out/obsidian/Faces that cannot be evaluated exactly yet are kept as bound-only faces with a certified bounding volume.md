---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 9"
location: "L453"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_9
---

# Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A model with a few unsupported faces loads and says unknown only near them

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> **Fallback and independent check.** Counting boundary crossings along straight rays from `p`. The
> kernel already has what it needs for that (ray against plane, cylinder, cone, sphere and torus,
> followed by the in-trim test). It is used in three places: at the marked features, as a
> second opinion in the tests, and in the P6 report on real files. If real files show gaps that ray
> counting cannot tolerate, the generalized winding number is the replacement (Jacobson 2013;
> Spainhour and Weiss 2025 for curved faces). It is not the primary method because it is global,
> approximate and slow: one accelerated example in Spainhour 2026 takes about two seconds for 125,000
> points on 14 CPU threads.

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

#graphify/rationale #graphify/EXTRACTED #community/Community_9