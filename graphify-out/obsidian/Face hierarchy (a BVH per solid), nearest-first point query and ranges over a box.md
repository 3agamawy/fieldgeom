---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L458"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.7 Ranges, the face hierarchy and per-cell face lists**
>
> This is how culling works for a face set. It uses the rule the architecture already had.
>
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
>
> Pujol and Chica 2023 build the same per-cell lists for triangle meshes with a tighter and more
> expensive test. P3 starts with the rule above and measures whether the tighter one is worth it.
>

Open in VS Code: [docs/ARCHITECTURE.md:458](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:458)
<!-- context:end -->

## Connections
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - `semantically_similar_to` [INFERRED]
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - `conceptually_related_to` [INFERRED]
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - `references` [INFERRED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics