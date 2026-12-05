---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Reading List Papers"
location: "L383"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Priority B papers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Priority B**
>
> The brief asks for these to be skimmed. For this section "Skimmed" means: the abstract, the
> conclusion and the passages found by searching for the terms that matter to us were read. Where
> less than that was read, the entry says so.
>
> **Swept volumes**
>
> **Wang, Yang, Chen, Xin, Tu, Wang. Swept Volume Computation with Enhanced Geometric Detail Preservation**
>
> - **Venue / year:** arXiv 2509.09325, 2025 (typeset for Computer Graphics Forum).
> - **Link:** https://arxiv.org/abs/2509.09325
> - **File:** `Wang-2025-SweptVolumeDetailPreservation.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M4.
> - **Summary:** Keeps the moving object still and follows each point of space backward along the
>   motion, then stores several distance fields in each tetrahedral cell so that the sharp detail
>   created where different instants of the motion meet is not rounded off.
> - **What it means for our design:** Independent support for making the inverted trajectory the
>   first sweep method in M4. Their "several fields per cell" is the same remedy as Sullivan's
>   per-cell reference list and our per-region expression. Output is a mesh with no certified
>   bound, so it is a comparison point and not something to adopt.
> - **Brief section 4:** No claim concerns it.
>
> **von Dziegielewski, Erbes, Schömer. Conservative Swept Volume Boundary Approximation**
>
> - **Venue / year:** ACM Symposium on Solid and Physical Modeling, 2010.
> - **Link:** https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf
> - **File:** `vonDziegielewski-2010-ConservativeSweptVolume.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M4.
> - **Summary:** Renders offset copies of the object's triangles, at every pose of a sampled
>   trajectory, into depth buffers. The result is a voxel set guaranteed to contain the swept
>   volume, from which a simplified mesh with a one-sided distance bound is extracted.
> - **What it means for our design:** It is the "conservative depth-buffer sweep" alternative named
>   in M4. A one-sided guarantee is exactly what collision checking needs and no more. It works on
>   meshes and reports run times of tens to hundreds of minutes, so the recommendation is to stub
>   it behind the sweep interface and not implement it unless a mesh-based tool has to be swept. I
>   did not check in the skim how the gap between trajectory samples is covered.
> - **Brief section 4:** No claim concerns it.
>
> **Peternell, Pottmann, Steiner, Zhao. Swept Volumes**
>
> - **Venue / year:** Computer-Aided Design and Applications, 2005.
> - **Link:** https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf
> - **File:** `Peternell-2005-SweptVolumes.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M4.
> - **Summary:** Finds the boundary of a swept volume from the points of the moving surface whose
>   velocity is tangent to the surface at each instant, and marches over a grid to output a mesh, a
>   spline surface or a point set. NC verification is named as an application.
> - **What it means for our design:** The tangency condition is the stationarity condition of our
>   minimum over the motion parameter. It gives a derivative test for the one-dimensional
>   minimization inside the sweep node and an independent check on the closest points that node
>   reports.
> - **Brief section 4:** No claim concerns it.
>
> **Abdel-Malek, Blackmore, Joy. Swept Volumes: Foundations, Perspectives, and Applications**
>
> - **Venue / year:** Review article, 2006 (author-hosted copy).
>
> *… 445 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:383](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:383)
<!-- context:end -->

## Connections
- [[Abdel-Malek, Blackmore, Joy 2006 Swept Volumes review]] - `references` [EXTRACTED]
- [[Bank, Bugdayci 2026 FusionCut, B-rep cutter-workpiece engagement]] - `references` [EXTRACTED]
- [[Behandish et al. 2019 Automated Process Planning for Turning]] - `references` [EXTRACTED]
- [[Chen, Zheng, Zhu 2026 review of machining process-route planning]] - `references` [EXTRACTED]
- [[Dutta et al. 2025 Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `references` [EXTRACTED]
- [[Harabin et al. 2024 Deep Neural Implicit Representation of Accessibility]] - `references` [EXTRACTED]
- [[Harabin, Behandish 2022 Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes]] - `references` [EXTRACTED]
- [[Ibaraki et al. 2004 Constant Engagement Tool Path Generation for 2D End Milling]] - `references` [EXTRACTED]
- [[Jacso et al. 2019 The fast constant engagement offsetting method]] - `references` [EXTRACTED]
- [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]] - `references` [EXTRACTED]
- [[Kurfess et al. Converting Multi-Axis Machine Tools into Subtractive 3D Printers (slide deck, not retrieved)]] - `references` [EXTRACTED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `references` [EXTRACTED]
- [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]] - `references` [EXTRACTED]
- [[Museth 2021 NanoVDB]] - `references` [EXTRACTED]
- [[Peternell et al. 2005 Swept Volumes]] - `references` [EXTRACTED]
- [[Qu et al. 2025 INF-3DP, Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing]] - `references` [EXTRACTED]
- [[Shapiro 2007 Semi-Analytic Geometry with R-Functions]] - `references` [EXTRACTED]
- [[Shen et al. 2025 Spiral Toolpaths by Scalar Field Optimization]] - `references` [EXTRACTED]
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - `references` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `references` [EXTRACTED]
- [[Van Hook 1986 Real-time shaded NC milling display (not retrieved)]] - `references` [EXTRACTED]
- [[Wang et al. 2025 Swept Volume Computation with Enhanced Geometric Detail Preservation]] - `references` [EXTRACTED]
- [[Zhang et al. 2025 B-Rep Distance Functions (BR-DF)]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]
- [[von Dziegielewski, Erbes, Schömer 2010 Conservative Swept Volume Boundary Approximation]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers