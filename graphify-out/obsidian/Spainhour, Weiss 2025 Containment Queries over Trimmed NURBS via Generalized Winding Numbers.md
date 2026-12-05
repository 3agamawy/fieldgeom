---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L1286"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Spainhour, Weiss 2025: Containment Queries over Trimmed NURBS via Generalized Winding Numbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude, second pass
> **Spainhour, Weiss. Robust Containment Queries over Collections of Trimmed NURBS Surfaces via Generalized Winding Numbers**
>
> - **Venue / year:** arXiv 2504.11435 (version 3, February 2026).
> - **Link:** https://arxiv.org/abs/2504.11435
> - **File:** `Spainhour-2025-WindingNumbersTrimmedNURBS.pdf`
> - **Status:** Not read (abstract only).
> - **Phase it matters for:** Phase 1: P2 (sign check and fallback) and P5.
> - **Why it is listed:** The method paper behind Spainhour 2026. From the abstract: the winding
>   number of a trimmed patch is turned into a line integral over the patch boundary and evaluated
>   with adaptive quadrature to a tolerance, so it works on CAD faces directly, without meshing and
>   without needing a watertight model. It is the candidate for the fallback sign on shells that
>   fail validation.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:1286](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1286)

Groups it belongs to:

- Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks: with [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]], [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]], [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]], [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]], [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]]
<!-- context:end -->

## Connections
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `cites` [EXTRACTED]
- [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]] - `semantically_similar_to` [INFERRED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers