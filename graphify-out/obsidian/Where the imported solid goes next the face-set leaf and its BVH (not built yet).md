---
source_file: "README.md"
type: "concept"
community: "Community 5"
location: "L110"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_5
---

# Where the imported solid goes next: the face-set leaf and its BVH (not built yet)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits › What is new: four points
> **3. STEP goes straight into the field, with no voxels and no triangles in between.** A STEP file
> is usually tessellated first, which adds chord error, or sampled onto a grid of distances, which
> loses sharp edges below the grid and fills the GPU's memory. fieldgeom evaluates the faces as the
> file states them: planes, cylinders, cones, spheres and tori inside their trimmed boundaries, and
> freeform faces as Bezier patches. The GPU's bricks hold lists of that geometry, not sampled
> distances.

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

#graphify/concept #graphify/EXTRACTED #community/Community_5