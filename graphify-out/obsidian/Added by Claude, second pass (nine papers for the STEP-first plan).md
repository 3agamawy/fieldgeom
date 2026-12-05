---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Reading List Papers"
location: "L1162"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Added by Claude, second pass (nine papers for the STEP-first plan)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Added by Claude, second pass**
>
> Nine papers found for the STEP-first plan, on the topics brief section 11 names. Six further
> additions are still allowed. Read status is stated honestly: four of the nine were not read
> beyond the abstract.
>
> **Bærentzen, Aanæs. Signed Distance Computation Using the Angle Weighted Pseudonormal**
>
> - **Venue / year:** IEEE Transactions on Visualization and Computer Graphics 11(3), 2005, 243-253.
> - **Link:** https://doi.org/10.1109/TVCG.2005.49 (open copy: the university's repository, see
>   `sources.tsv`)
> - **File:** `Baerentzen-2005-AngleWeightedPseudonormal.pdf`
> - **Status:** Skimmed (the theorem, the idea of its proof, the edge and vertex cases).
> - **Phase it matters for:** Phase 1: P2 (the sign of the face-set leaf).
> - **Summary:** For a closed triangle mesh, proves that the sign of the distance at a point is the
>   sign of the dot product between the direction to the closest surface point and a normal chosen
>   by where that closest point lies: the face normal inside a face, the sum of the two face
>   normals on an edge, and at a vertex the sum of the incident face normals weighted by each
>   face's corner angle. It shows that other weightings can give the wrong sign.
> - **What it means for our design:**
>   - This is the basis of the primary sign rule in P2. STEP gives the same information
>     explicitly: which faces meet at each edge and vertex, and their surface normals.
>   - Extension to curved faces, my own argument and to be validated by the P2 tests: the sign
>     depends only on the tangent planes at the closest point, so the rule applies with the face
>     normals taken at the closest point and the corner angles measured between the edge tangents
>     at the vertex.
>   - Known failure case, also to be tested: where two faces meet with opposite normals (a knife
>     edge of the solid) the summed normal vanishes. The leaf must detect this and take the sign
>     from the fallback, or report the sign as not certified.
> - **Brief section 4:** No claim concerns it.
>
> **Bao, Shen, Wang. Fast and Robust Point Containment Queries on Trimmed Surface**
>
> - **Venue / year:** arXiv 2510.25159, 2025.
> - **Link:** https://arxiv.org/abs/2510.25159
> - **File:** `Bao-2025-PointContainmentTrimmedSurface.pdf`
> - **Status:** Skimmed (the parameter-domain method, the periodic case, the tolerance near the
>   boundary).
> - **Phase it matters for:** Phase 1: P2 (the test "is this surface point inside the face") and P5.
> - **Summary:** Decides whether a point of a surface lies inside the trimmed region by computing
>   the winding number of the trimming curves in the surface's parameter domain. Periodic surfaces
>   such as cylinders and tori are handled by unrolling the curves onto the covering plane.
> - **What it means for our design:**
>   - This is the test P2 needs to decide whether a closest point on the untrimmed surface belongs
>     to the face. For our analytic surfaces the common trim curves have exact images in the
>     parameter domain (lines and sinusoids on a cylinder, coordinate lines on a torus), which
>     makes the test cheap.
>   - The paper treats points within a tolerance of the trim boundary as on the boundary. We go
>     one step further, by my own argument: a wrong decision can only happen within a band of
>     width `delta` around the boundary, and then the distance error is at most `delta`, because
>     the boundary edges are always candidates too. So `delta` is added to the reported error
>     bound and no decision near the boundary has to be exact.
> - **Brief section 4:** No claim concerns it.
>
> **Pujol, Chica. Triangle Influence Supersets for Fast Distance Computation**
>
> - **Venue / year:** Computer Graphics Forum 42(6), 2023.
> - **Link:** https://doi.org/10.1111/cgf.14861
> - **File:** `Pujol-2023-TriangleInfluenceSupersets.pdf`
> - **Status:** Skimmed (the structure and the rule for discarding triangles per node).
>
> *… 92 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:1162](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1162)
<!-- context:end -->

## Connections
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - `references` [EXTRACTED]
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - `references` [EXTRACTED]
- [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]] - `references` [EXTRACTED]
- [[Johnson, Cohen 2005 Distance Extrema for Spline Models Using Tangent Cones]] - `references` [EXTRACTED]
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - `references` [EXTRACTED]
- [[Koch et al. 2019 ABC, a big CAD model dataset]] - `references` [EXTRACTED]
- [[Krishnamurthy et al. 2009 NURBS modeling operations on the GPU]] - `references` [EXTRACTED]
- [[Pujol, Chica 2023 Triangle Influence Supersets]] - `references` [EXTRACTED]
- [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers