---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 204"
location: "L527"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_204
---

# Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.7 Ranges, the face hierarchy and per-cell face lists
> - **Face hierarchy.** Each solid gets a bounding volume hierarchy over its faces, built once at
>   import in the solid's own frame. Instances of the same part share it.
> - **Point query.** The hierarchy is searched nearest-first. A branch is skipped when the distance
>   from `p` to its bounding box is larger than the best distance found so far. A skipped branch
>   cannot contain a closer point, so the result is the exact minimum over all faces.
> - **Range over a box** with centre `c` and half-diagonal `r`. A lower bound `lo` on the unsigned
>   distance comes from the bounding boxes. An upper bound `hi` is the unsigned distance at `c` plus
>   `r`. If `lo > 0` the boundary does not enter the box, so the sign is the same throughout and the
>   range is `[lo, hi]` or `[-hi, -lo]`. Otherwise it is `[-hi, hi]`. The range is intersected with
>   "value at `c` plus and minus `r`", which is valid because the leaf is a distance.
> - **Per-cell face list.** For a cell of the spatial cache, face `F` is dropped when the smallest
>   distance it could have anywhere in the cell is strictly larger than the largest distance some
>   other face could have there. That is the pruning rule of section 7.2 applied to "minimum over
>   faces". A dropped face can never be the nearest one in the cell, not even in a tie, so the
>   value, the closest point and the face identity are the same with and without the list.
> - **The sign survives pruning.** Each edge record names both of its surfaces and each vertex record
>   carries its weighted normal. A cell's list therefore has what section 4.4 needs even when a
>   neighbouring face was dropped.

Open in VS Code: [docs/ARCHITECTURE.md:527](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:527)
<!-- context:end -->

## Connections
- [[Assembly]] - `conceptually_related_to` [INFERRED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `references` [EXTRACTED]
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - `references` [INFERRED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_204