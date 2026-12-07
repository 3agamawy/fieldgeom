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

> [!quote] [[README|README.md]] › fieldgeom › Step 1, done: reading and viewing STEP
> Measured in December 2026, with details in [[reportsP1|`docs/reports/P1.md`]]: 184 tests
> pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
> files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
> closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
> tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
> because they lie on a B-spline surface or have a B-spline edge.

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