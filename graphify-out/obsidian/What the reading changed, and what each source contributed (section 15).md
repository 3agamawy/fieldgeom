---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reading List Papers"
location: "L1377"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# What the reading changed, and what each source contributed (section 15)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **15. What the reading changed, and what each source contributed**
>
> Changes from the second reading pass:
>
> | Source | Change |
> |---|---|
> | Bærentzen and Aanæs 2005 | The sign of an imported solid comes from the nearest face, edge or vertex (section 4.4) |
> | Spainhour 2026, Spainhour and Weiss 2025, Jacobson 2013 | Winding numbers are the check and the replacement fallback, not the primary sign. Their reported loading failures on public CAD files are why the reader validates every loop and reports instead of guessing |
> | Bao 2025 | The in-trim test works on the surface with tolerance near the boundary. Extended here into an error-bound term (section 4.3) |
> | Barbier 2025 | Confirms value-preserving pruning. The GPU may form ranges from centre values. Far-field constants only classify (sections 6.3, 7.2) |
> | Hart 1996 | Uniform scale added to the class table. The cone kernel must treat the apex region to claim EXACT |
> | Pujol and Chica 2023 | Per-cell face lists as in section 4.7, with a tighter optional test |
> | Snyder 1992, second pass | The plan for certified closest points on B-spline faces (section 4.10) |
> | Shapiro 2007, second pass | Converting a B-rep to a Boolean expression was considered and not taken: it needs extra separating surfaces and loses exact distance |
> | Hasegawa 2018 | The brief's profile figures are confirmed. Effort belongs in swept-distance evaluation (section 8) |
>
> What each source is used for:
>
> | Source | Used for |
> |---|---|
> | Sullivan 2012 | per-cell reference lists, count-based subdivision, inverted trajectory, the C1 test |
> | Keeter 2020 | interval pruning rule, per-region tapes, wide shallow hierarchy on the GPU |
> | Pei 2026 | the idea of a per-query certificate with an honest "unknown" |
> | Snyder 1992 | range functions as the universal interface, branch-and-bound queries |
> | Bálint 2019, Hart 1996 | the offset rule; the classical rules for distance bounds |
> | Galin 2020, Barbier 2025 | rate-of-change bounds as a second range enclosure |
> | Bærentzen 2005, Bao 2025, Pujol 2023 | the face-set leaf: sign, in-trim test, per-cell face lists |
> | Wang 2024, Sellán 2021, von Dziegielewski 2010 | M4 alternatives and two ideas reused in our own sweep |
> | Schnös 2021, Kurfess 2018, Miers 2021, Hasegawa 2018 | what the voxel and sampled-field baselines are and how their accuracy is stated |
> | Sifakis 2026 | NanoVDB as a dynamic GPU index |
> | Bank 2026 | engagement as a region on the tool surface |
> | Ju 2002, Kobbelt 2001 | mesh extraction |
> | Shapiro 2007 | R-function blends for M7 |
>

Open in VS Code: [docs/ARCHITECTURE.md:1377](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1377)
<!-- context:end -->

## Connections
- [[Bank, Bugdayci 2026 FusionCut, B-rep cutter-workpiece engagement]] - `cites` [EXTRACTED]
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - `cites` [EXTRACTED]
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Bálint, Valasek, Gergó 2019 Operations on Signed Distance Functions]] - `cites` [EXTRACTED]
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - `cites` [EXTRACTED]
- [[Considered and not taken converting a B-rep to a Boolean expression]] - `references` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `cites` [EXTRACTED]
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `cites` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `cites` [EXTRACTED]
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `cites` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `cites` [EXTRACTED]
- [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]] - `cites` [EXTRACTED]
- [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]] - `cites` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `cites` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `references` [EXTRACTED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]
- [[Pujol, Chica 2023 Triangle Influence Supersets]] - `cites` [EXTRACTED]
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `cites` [EXTRACTED]
- [[Second pass (brief version 2) what was asked and what was done]] - `references` [EXTRACTED]
- [[Sellán, Aigerman, Jacobson 2021 Swept Volumes via Spacetime Numerical Continuation]] - `cites` [EXTRACTED]
- [[Shapiro 2007 Semi-Analytic Geometry with R-Functions]] - `cites` [EXTRACTED]
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - `cites` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `cites` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[Wang et al. 2024 Implicit Swept Volume SDF]] - `cites` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[von Dziegielewski, Erbes, Schömer 2010 Conservative Swept Volume Boundary Approximation]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers