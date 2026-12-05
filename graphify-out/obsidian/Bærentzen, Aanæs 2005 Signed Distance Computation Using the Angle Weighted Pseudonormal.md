---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Face-Set Leaf and Numerics"
location: "L1168"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Bærentzen, Aanæs 2005: Signed Distance Computation Using the Angle Weighted Pseudonormal

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude, second pass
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

Open in VS Code: [docs/refs/READING_LIST.md:1168](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1168)

Groups it belongs to:

- Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks: with [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]], [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]], [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]], [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]], [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]]
<!-- context:end -->

## Connections
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics