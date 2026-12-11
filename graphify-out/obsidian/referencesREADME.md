---
source_file: "research/references/README.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# references/README.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [research/references/README.md](vscode://file/C:/Users/3agamawy/fieldgeom/research/references/README.md) · 97 lines

Recent commits:

- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-04 · `0b0d62616` · docs: research/references lists the reference papers with links

### Full text

#### References

The papers and talks that fieldgeom's design draws on. The reading list holds 66 documents with
notes: 60 have been obtained and 6 have not yet.

The PDF files themselves are not part of this repository. They stay on the project's own computer,
in this folder and in `docs/refs/`, and git ignores them. Each title below links to where the
document can be read.

- What each source gave the design, where fieldgeom differs from it, and whether it is in use or
  only planned: [[REFERENCES_1|docs/REFERENCES.md]]
- Notes on every document, written in the project's own words (what it shows, how far it was read,
  where it matters for the project): [[refsREADING_LIST|docs/refs/READING_LIST.md]]
- Why six documents are not here yet: [[refsMISSING|docs/refs/MISSING.md]]
- The download addresses, as `tools/fetch_refs.py` reads them:
  `docs/refs/sources.tsv`

##### Obtained

Sorted by first author. Row 6 has two files: the paper and the slides of its talk. For rows 19 and
26 no open copy is known, so their links lead to the publisher's page. Row 38 links to the
publisher's page as well: the copy read is the first author's own, as the Internet Archive keeps
it.

| # | Authors | Title | Year | File |
|---|---|---|---|---|
| 1 | Abdel-Malek, Blackmore, Joy | [Swept Volumes: Foundations, Perspectives, and Applications](https://user.engineering.uiowa.edu/~amalek/papers/swept-volume-review.pdf) | 2006 | `AbdelMalek-2006-SweptVolumesReview.pdf` |
| 2 | Bærentzen, Aanæs | [Signed Distance Computation Using the Angle Weighted Pseudonormal](https://backend.orbit.dtu.dk/ws/portalfiles/portal/3977815/B_rentzen.pdf) | 2005 | `Baerentzen-2005-AngleWeightedPseudonormal.pdf` |
| 3 | Bálint, Valasek, Gergó | [Operations on Signed Distance Functions](https://cyber.bibl.u-szeged.hu/index.php/actcybern/article/view/4004) | 2019 | `Balint-2019-OperationsOnSDFs.pdf` |
| 4 | Bank, Bugdayci | [FusionCut: Boundary Representation (B-Rep) Based and Cloud-Ready Cutter Workpiece Engagement (CWE) for Virtual Machining](https://arxiv.org/abs/2603.03504) | 2026 | `Bank-2026-FusionCut.pdf` |
| 5 | Bao, Shen, Wang | [Fast and Robust Point Containment Queries on Trimmed Surface](https://arxiv.org/abs/2510.25159) | 2025 | `Bao-2025-PointContainmentTrimmedSurface.pdf` |
| 6 | Barbier, Sanchez, Paris, Michel, Lambert, Boubekeur, Paulin, Thonat | [Lipschitz Pruning: Hierarchical Simplification of Primitive-Based SDFs](https://diglib.eg.org/handle/10.1111/cgf70057) | 2025 | `Barbier-2025-LipschitzPruning.pdf`, `Barbier-2025-LipschitzPruningSlides.pdf` (talk slides) |
| 7 | Barill, Dickson, Schmidt, Levin, Jacobson | [Fast Winding Numbers for Soups and Clouds](https://www.dgp.toronto.edu/projects/fast-winding-numbers/fast-winding-numbers-for-soups-and-clouds-siggraph-2018-barill-et-al.pdf) | 2018 | `Barill-2018-FastWindingNumbers.pdf` |
| 8 | Behandish, Nelaturi, de Kleer | [Automated Process Planning for Hybrid Manufacturing](https://arxiv.org/abs/1805.07035) | 2018 | `Behandish-2018-HybridManufacturingPlanning.pdf` |
| 9 | Behandish, Nelaturi, Verma, Allard | [Automated Process Planning for Turning: A Feature-Free Approach](https://arxiv.org/abs/1905.09434) | 2019 | `Behandish-2019-TurningFeatureFree.pdf` |
| 10 | Chen, Zheng, Zhu | [A review of intelligent decision-making and planning methods for machining process routes](https://www.frontiersin.org/journals/mechanical-engineering/articles/10.3389/fmech.2026.1842661/full) | 2026 | `Chen-2026-MachiningRoutePlanningReview.pdf` |
| 11 | Dutta, Zhang, Liu, Chen, Wang | [Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing](https://arxiv.org/abs/2511.17578) | 2025 | `Dutta-2025-NeuralFieldProcessPlanning.pdf` |
| 12 | Fayolle, Maltsev | [PyFRep: Shape Modeling with Differentiable Function Representation](https://arxiv.org/abs/2504.14216) | 2025 | `Fayolle-2025-PyFRep.pdf` |
| 13 | Frisken, Perry, Rockwood, Jones | [Adaptively Sampled Distance Fields: A General Representation of Shape for Computer Graphics](https://www.merl.com/publications/docs/TR2000-15.pdf) | 2000 | `Frisken-2000-AdaptivelySampledDistanceFields.pdf` |
| 14 | Frisken, Perry | [Designing with Distance Fields](https://www.merl.com/publications/docs/TR2006-054.pdf) | 2006 | `Frisken-2006-DesigningWithDistanceFields.pdf` |
| 15 | Galin, Guérin, Paris, Peytavie | [Segment Tracing Using Local Lipschitz Bounds](https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf) | 2020 | `Galin-2020-SegmentTracing.pdf` |
| 16 | Harabin, Behandish | [Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes](https://arxiv.org/abs/2205.11805) | 2022 | `Harabin-2022-HybridPlanningArbitraryShapes.pdf` |
| 17 | Harabin, Mirzendehdel, Behandish | [Deep Neural Implicit Representation of Accessibility for Multi-Axis Manufacturing](https://arxiv.org/abs/2409.02115) | 2024 | `Harabin-2024-NeuralAccessibility.pdf` |
| 18 | Hart | [Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf) | 1996 | `Hart-1996-SphereTracing.pdf` |
| 19 | Hasegawa, Rosso, Tsuzuki | [Interactive CNC simulation using distance fields](https://doi.org/10.1080/0951192X.2018.1481298) | 2018 | `Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf` |
| 20 | Huang, Yu, Chen, Geiger, Gao | [2D Gaussian Splatting for Geometrically Accurate Radiance Fields](https://arxiv.org/abs/2403.17888) | 2024 | `Huang-2024-2DGaussianSplatting.pdf` |
| 21 | Ibaraki, Ikeda, Yamaji, Matsubara, Kakino, Nishida | [Constant Engagement Tool Path Generation for Two-dimensional End Milling](https://mecdes.hiroshima-u.ac.jp/~ibaraki.h0523/pubs/papers/jusfa04_ibaraki.pdf) | 2004 | `Ibaraki-2004-ConstantEngagement2D.pdf` |
| 22 | Jacobson, Kavan, Sorkine-Hornung | [Robust Inside-Outside Segmentation using Generalized Winding Numbers](https://igl.ethz.ch/projects/winding-number/) | 2013 | `Jacobson-2013-GeneralizedWindingNumbers.pdf` |
| 23 | Jacso, Matyasi, Szalay | [The fast constant engagement offsetting method for generating milling tool paths](https://link.springer.com/article/10.1007/s00170-019-03834-8) | 2019 | `Jacso-2019-FastConstantEngagementOffsetting.pdf` |
| 24 | Johnson, Cohen | [Distance Extrema for Spline Models Using Tangent Cones](https://users.cs.utah.edu/~dejohnso/GraphicsInterface2005_splinecones.pdf) | 2005 | `Johnson-2005-DistanceExtremaTangentCones.pdf` |
| 25 | Ju, Losasso, Schaefer, Warren | [Dual Contouring of Hermite Data](https://www.cs.wustl.edu/~taoju/research/dualContour.pdf) | 2002 | `Ju-2002-DualContouringHermiteData.pdf` |
| 26 | Kabaldin, Shatagin | [Artificial Intelligence and Cyberphysical Machining Systems in Digital Production](https://doi.org/10.3103/S1068798X20040115) | 2020 | `Kabaldin-2020-AIAndCyberphysicalMachining.pdf` |
| 27 | Karakoç | [A Toolpath Generator Based on Signed Distance Fields and Clustering Algorithms for Optimized Additive Manufacturing](https://acris.aalto.fi/ws/portalfiles/portal/163440654/jmmp-08-00199.pdf) | 2024 | `Karakoc-2024-SDFToolpathGeneratorAM.pdf` |
| 28 | Karras | [Maximizing Parallelism in the Construction of BVHs, Octrees, and k-d Trees](https://research.nvidia.com/sites/default/files/pubs/2012-06_Maximizing-Parallelism-in/karras2012hpg_paper.pdf) | 2012 | `Karras-2012-ParallelBVHConstruction.pdf` |
| 29 | Keeter | [Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces](https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf) | 2020 | `Keeter-2020-MassivelyParallelRendering.pdf` |
| 30 | Keeter | [Implicit kernels for solid modeling](https://www.mattkeeter.com/research/kernels.pdf) (talk slides) | 2018 | `Keeter-ImplicitKernelsSolidModeling.pdf` |
| 31 | Kensler | [Ray Tracing CSG Objects Using Single Hit Intersections](http://xrt.wikidot.com/local--files/doc:csg/CSG.pdf) | 2006 | `Kensler-2006-CSGSingleHitIntersections.pdf` |
| 32 | Knoll, Hijazi, Kensler, Schott, Hansen, Hagen | [Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic](https://www.sci.utah.edu/~knolla/cgrtia.pdf) | 2009 | `Knoll-2009-ImplicitsIntervalAffineArithmetic.pdf` |
| 33 | Kobbelt, Botsch, Schwanecke, Seidel | [Feature Sensitive Surface Extraction from Volume Data](https://www.graphics.rwth-aachen.de/media/papers/feature1.pdf) | 2001 | `Kobbelt-2001-FeatureSensitiveSurfaceExtraction.pdf` |
| 34 | Koch, Matveev, Jiang, Williams and others | [ABC: A Big CAD Model Dataset For Geometric Deep Learning](https://arxiv.org/abs/1812.06216) | 2019 | `Koch-2019-ABCDataset.pdf` |
| 35 | Krishnamurthy, Khardekar, McMains, Haller, Elber | [Performing Efficient NURBS Modeling Operations on the GPU](https://mcmains.me.berkeley.edu/pubs/TVCG09krishnamurthyMcMainsEtAl.pdf) | 2009 | `Krishnamurthy-2009-NURBSModelingOperationsGPU.pdf` |
| 36 | Kurfess, Silberglied, Lynn, Saleeby, Tucker, Saldana | [Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies](https://par.nsf.gov//servlets/purl/10064948) | 2018 | `Kurfess-2018-VoxelCNCCompressor.pdf` |
| 37 | Liu, Zhao, Sun, Yue | [Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces](https://arxiv.org/abs/2005.07823) | 2020 | `Liu-2020-InspectionPathPlanning.pdf` |
| 38 | Mark, McMillan, Bishop | [Post-Rendering 3D Warping](https://doi.org/10.1145/253284.253292) | 1997 | `Mark-1997-PostRendering3DWarping.pdf` |
| 39 | Miers, Tucker, Kurfess, Saldana | [Voxel-Based Modeling of Transient Material Removal in Machining](https://par.nsf.gov/servlets/purl/10327432) | 2021 | `Miers-VoxelTransientMaterialRemoval.pdf` |
| 40 | Müller, Evans, Schied, Keller | [Instant Neural Graphics Primitives with a Multiresolution Hash Encoding](https://arxiv.org/abs/2201.05989) | 2022 | `Mueller-2022-InstantNeuralGraphicsPrimitives.pdf` |
| 41 | Museth | [NanoVDB: A GPU-Friendly and Portable VDB Data Structure for Real-Time Rendering and Simulation](https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf) | 2021 | `Museth-2021-NanoVDB.pdf` |
| 42 | Pei | [Witnessed Boolean Contracts: Sound Local Distance Guarantees for Approximate Implicit CSG](https://arxiv.org/abs/2610.39650) | 2026 | `Pei-2026-WitnessedBooleanContracts.pdf` |
| 43 | Peternell, Pottmann, Steiner, Zhao | [Swept Volumes](https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf) | 2005 | `Peternell-2005-SweptVolumes.pdf` |
| 44 | Pujol, Chica | [Triangle Influence Supersets for Fast Distance Computation](https://diglib.eg.org/bitstream/handle/10.1111/cgf14861/v42i6_40_14861.pdf) | 2023 | `Pujol-2023-TriangleInfluenceSupersets.pdf` |
| 45 | Qu, Huang, Guo, Sun, Lyu, Dai, Yam, Fang | [INF-3DP: Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing](https://arxiv.org/abs/2509.05345) | 2025 | `Qu-2025-INF3DP.pdf` |
| 46 | Saye | [High-Order Quadrature Methods for Implicitly Defined Surfaces and Volumes in Hyperrectangles](https://math.lbl.gov/saye/96629.pdf) | 2015 | `Saye-2015-ImplicitQuadrature.pdf` |
| 47 | Schnös, Hartmann, Obst, Glashagen | [GPU accelerated voxel-based machining simulation](https://link.springer.com/article/10.1007/s00170-021-07001-w) | 2021 | `Schnoes-2021-GPUVoxelMachiningSimulation.pdf` |
| 48 | Sellán, Aigerman, Jacobson | [Swept Volumes via Spacetime Numerical Continuation](https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf) | 2021 | `Sellan-2021-SweptVolumesSpacetime.pdf` |
| 49 | Shapiro | [Semi-Analytic Geometry with R-Functions](https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf) | 2007 | `Shapiro-2007-SemiAnalyticGeometryRFunctions.pdf` |
| 50 | Sharp, Jacobson | [Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis](https://arxiv.org/abs/2202.02444) | 2022 | `Sharp-2022-SpelunkingTheDeep.pdf` |
| 51 | Shen, Xu, Qi, Zhang, Ding | [Topology-Preserving Scalar Field Optimization for Boundary-Conforming Spiral Toolpaths on Multiply Connected Freeform Surfaces](https://arxiv.org/abs/2512.22502) | 2025 | `Shen-2025-SpiralToolpathsScalarField.pdf` |
| 52 | Sifakis, Williams, Horvath, Sawhney, Harris, Swartz, Museth | [Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB](https://arxiv.org/abs/2611.08665) | 2026 | `Sifakis-2026-DynamicGPUSparseGridsNanoVDB.pdf` |
| 53 | Snyder | [Interval Analysis for Computer Graphics](https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf) | 1992 | `Snyder-1992-IntervalAnalysis.pdf` |
| 54 | Spainhour, Weiss | [Robust Containment Queries over Collections of Trimmed NURBS Surfaces via Generalized Winding Numbers](https://arxiv.org/abs/2504.11435) | 2025 | `Spainhour-2025-WindingNumbersTrimmedNURBS.pdf` |
| 55 | Spainhour, Whitlock, Weiss | [Spatially Accelerated Winding Numbers for Curved Geometry](https://arxiv.org/abs/2605.19200) | 2026 | `Spainhour-2026-WindingNumbersCurvedGeometry.pdf` |
| 56 | Sullivan, Erdim, Perry, Frisken | [High Accuracy NC Milling Simulation Using Composite Adaptively Sampled Distance Fields](https://merl.com/publications/docs/TR2012-025.pdf) | 2012 | `Sullivan-2012-CompositeADFMilling.pdf` |
| 57 | von Dziegielewski, Erbes, Schömer | [Conservative Swept Volume Boundary Approximation](https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf) | 2010 | `vonDziegielewski-2010-ConservativeSweptVolume.pdf` |
| 58 | Wang, Zhang, Zhang, Zeng, Yu, Xu, Xu, Gao | [Implicit Swept Volume SDF: Enabling Continuous Collision-Free Trajectory Generation for Arbitrary Shapes](https://arxiv.org/abs/2405.00362) | 2024 | `Wang-2024-ImplicitSweptVolumeSDF.pdf` |
| 59 | Wang, Yang, Chen, Xin, Tu, Wang | [Swept Volume Computation with Enhanced Geometric Detail Preservation](https://arxiv.org/abs/2509.09325) | 2025 | `Wang-2025-SweptVolumeDetailPreservation.pdf` |
| 60 | Zhang, Jayaraman, Xu, Furukawa | [B-Rep Distance Functions (BR-DF)](https://arxiv.org/abs/2511.14870) | 2025 | `Zhang-2025-BRepDistanceFunctions.pdf` |

##### Not obtained yet

| Authors | Title | Year | Link |
|---|---|---|---|
| Dekkers, van Overveld, Golsteijn | Combining CSG modeling with soft blending using Lipschitz-based implicit surfaces | 2004 | https://doi.org/10.1007/s00371-002-0198-3 |
| Duff | Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry | 1992 | https://doi.org/10.1145/142920.134027 |
| Farjana, Han | Mechanisms of Persistent Identification of Topological Entities in CAD Systems: A Review | 2018 | https://doi.org/10.1016/j.aej.2018.01.007 |
| Kurfess et al. | Converting Multi-Axis Machine Tools into Subtractive 3D Printers by using Intelligent Discrete Geometry Data Structures (slide deck) | not given | https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf |
| Roth | Ray Casting for Modeling Solids | 1982 | https://doi.org/10.1016/0146-664X%2882%2990169-1 |
| Van Hook | Real-time shaded NC milling display | 1986 | https://doi.org/10.1145/15886.15887 |
<!-- context:end -->

## Connections
- [[Not obtained yet four documents]] - `references` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[Repository layout]] - `references` [EXTRACTED]
- [[The PDF files stay on the project's computer and git ignores them]] - `references` [EXTRACTED]
- [[fetch_refs.py]] - `references` [EXTRACTED]
- [[refsMISSING]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84