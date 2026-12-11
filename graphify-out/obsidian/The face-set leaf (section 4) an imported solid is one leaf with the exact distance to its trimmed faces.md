---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L236"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** An imported solid is EXACT on both sides, unlike a Boolean expression of primitives

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.2 Distance classes
> The table is covered by the P2 property tests: declared-EXACT sides are compared with brute-force
> distances, declared-LOWER-BOUND sides are attacked with counterexample searches, and a known crease
> case checks that the classifier does not claim EXACT where it is not. Hart 1996 and Barbier 2025,
> read in the second pass, agree with the rules for union, intersection, complement and difference.
> The per-side tracking is my own derivation.

Open in VS Code: [docs/ARCHITECTURE.md:236](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:236)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[Considered and not taken converting a B-rep to a Boolean expression]] - `conceptually_related_to` [INFERRED]
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [INFERRED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `references` [EXTRACTED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `references` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - `semantically_similar_to` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]
- [[What the tests must show before the face set is relied on (section 4.11)]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168