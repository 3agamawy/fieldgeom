---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L1425"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# What the reading changed, and what each source contributed (section 15)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.4 Where customer CAD files are stored and who can see them**
>
> In Phase 1 the service runs on the user's own machine:
>
> - An uploaded file goes from the browser to the local service and into a project folder on the
>   local disk. Nothing leaves the machine. The service makes no outgoing connections and sends no
>   usage data.
> - The service listens on the loopback address only, and requires a random token created at start,
>   so another program or web page on the same machine cannot read projects through it.
>
> For the other ways of running it, the answer depends on the option chosen in section 13.5, and the
> table there states it for each. The design constraint is the same in all of them: storage sits
> behind one interface (a local folder now, an object store later), every request carries who is
> asking and for which customer, and those two facts are checked in one place.
>

Open in VS Code: [docs/ARCHITECTURE.md:1425](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1425)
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

#graphify/concept #graphify/EXTRACTED #community/Community_2