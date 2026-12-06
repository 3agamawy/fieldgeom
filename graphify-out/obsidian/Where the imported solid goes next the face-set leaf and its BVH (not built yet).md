---
source_file: "README.md"
type: "concept"
community: "Exchange-File Records"
location: "L110"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Where the imported solid goes next: the face-set leaf and its BVH (not built yet)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Step 1, done: reading and viewing STEP
> **Where the imported solid goes next: the face-set leaf and its BVH**
>
> Step 1 reads a solid as exact faces. Step 2 turns that solid into one building block of the field,
> the face-set leaf, and searches its faces through a bounding volume hierarchy (BVH). The two
> interactives show that design. Neither is built yet.
>
> [[imgface-set.png|![A probe point measured against the five faces of a plate with a hole]]](https://3agamawy.github.io/fieldgeom/interactives/#face-set)
>
> **The face-set leaf.** To answer one query the leaf measures the distance to every face, keeps the
> closest, and reads inside or outside from the normal at the closest point. The answer names the
> face it came from.
>
> [[imgbvh.png|![Nested boxes around the faces, with the boxes a query skips]]](https://3agamawy.github.io/fieldgeom/interactives/#bvh)
>
> **The BVH.** The faces are grouped into nested boxes. A query skips every box that is farther away
> than the closest face found so far, so it measures a handful of faces and still returns exactly
> the same answer.
>

Open in VS Code: [README.md:110](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:110)
<!-- context:end -->

## Connections
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[imgbvh.png]] - `references` [EXTRACTED]
- [[imgface-set.png]] - `references` [EXTRACTED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records