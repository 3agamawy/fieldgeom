---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Face-Set Leaf and Numerics"
location: "L1193"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Bao, Shen, Wang 2025: Point Containment Queries on Trimmed Surfaces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude, second pass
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

Open in VS Code: [docs/refs/READING_LIST.md:1193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1193)

Groups it belongs to:

- Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks: with [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]], [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]], [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]], [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]], [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]]
<!-- context:end -->

## Connections
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - `conceptually_related_to` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics