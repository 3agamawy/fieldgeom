---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L857"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Spainhour, Whitlock, Weiss 2026: Spatially Accelerated Winding Numbers for Curved Geometry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Later CAD import
> **Spainhour, Whitlock, Weiss. Spatially Accelerated Winding Numbers for Curved Geometry**
>
> - **Venue / year:** arXiv 2605.19200, 2026.
> - **Link:** https://arxiv.org/abs/2605.19200
> - **File:** `Spainhour-2026-WindingNumbersCurvedGeometry.pdf`
> - **Status:** Skimmed. Second pass: re-read in depth (the method, the accuracy controls, the STEP
>   test set and its failures).
> - **Phase it matters for:** Phase 1: P2 (independent check of the sign) and P5 (trimmed B-spline
>   faces).
> - **Summary:** Makes the generalized winding number fast for trimmed NURBS models by integrating
>   nearby patches numerically to a tolerance and approximating distant clusters through a
>   hierarchy. The result is an approximate winding number that is rounded to decide containment,
>   and it stays usable for models with gaps.
> - **What it means for our design:**
>   - It answers inside or outside only. It gives no distance and no bound on one. So it cannot be
>     the P2 leaf by itself, and the exact distance to trimmed faces is our own work.
>   - Its role in P2 is an independent check of our sign. Our primary sign comes from the nearest
>     face, edge or vertex and from the topology that STEP states explicitly, which is local and
>     exact for a valid closed shell. A winding number is global and tolerant of gaps, which makes
>     it the right cross-check in tests and the candidate fallback for shells that fail validation.
>   - Cost is why it is not the primary path. One of the paper's own accelerated examples takes
>     about two seconds for 125,000 query points on 14 CPU threads.
>   - Two warnings for P1 and P6. The paper reads STEP through an existing B-rep kernel and still
>     reports that roughly 800 of 10,000 files of a public CAD collection failed to load. And
>     trimming loops that are not closed break the method. Our reader must validate every loop
>     and report what it finds.
> - **Brief section 4, verified:** "addresses inside/outside on curved B-reps" and does not give a
>   certified distance: **confirmed.**
>
> ---
>

Open in VS Code: [docs/refs/READING_LIST.md:857](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:857)

Groups it belongs to:

- Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks: with [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]], [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]], [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]], [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]], [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]]
<!-- context:end -->

## Connections
- [[Barill et al. 2018 Fast Winding Numbers for Soups and Clouds]] - `semantically_similar_to` [INFERRED]
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - `conceptually_related_to` [EXTRACTED]
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `cites` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `conceptually_related_to` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]] - `conceptually_related_to` [EXTRACTED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `conceptually_related_to` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers