# References

The papers and talks that fieldgeom's design draws on. The reading list holds 57 documents with
notes: 53 have been obtained and 4 have not yet. Nine more were named with the engineering roadmap
of 2026-12-10. They have not been obtained or read, and they are in the last table.

The PDF files themselves are not part of this repository. They stay on the project's own computer,
in this folder and in `docs/refs/`, and git ignores them. Each title below links to where the
document can be read.

- What each source gave the design, where fieldgeom differs from it, and whether it is in use or
  only planned: [docs/REFERENCES.md](../../docs/REFERENCES.md)
- Notes on every document, written in the project's own words (what it shows, how far it was read,
  where it matters for the project): [docs/refs/READING_LIST.md](../../docs/refs/READING_LIST.md)
- Why four documents are not here yet: [docs/refs/MISSING.md](../../docs/refs/MISSING.md)
- The download addresses, as `tools/fetch_refs.py` reads them:
  [docs/refs/sources.tsv](../../docs/refs/sources.tsv)

## Obtained

Sorted by first author. Row 6 has two files: the paper and the slides of its talk. For rows 18 and
24 no open copy is known, so their links lead to the publisher's page.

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
| 12 | Frisken, Perry, Rockwood, Jones | [Adaptively Sampled Distance Fields: A General Representation of Shape for Computer Graphics](https://www.merl.com/publications/docs/TR2000-15.pdf) | 2000 | `Frisken-2000-AdaptivelySampledDistanceFields.pdf` |
| 13 | Frisken, Perry | [Designing with Distance Fields](https://www.merl.com/publications/docs/TR2006-054.pdf) | 2006 | `Frisken-2006-DesigningWithDistanceFields.pdf` |
| 14 | Galin, Guérin, Paris, Peytavie | [Segment Tracing Using Local Lipschitz Bounds](https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf) | 2020 | `Galin-2020-SegmentTracing.pdf` |
| 15 | Harabin, Behandish | [Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes](https://arxiv.org/abs/2205.11805) | 2022 | `Harabin-2022-HybridPlanningArbitraryShapes.pdf` |
| 16 | Harabin, Mirzendehdel, Behandish | [Deep Neural Implicit Representation of Accessibility for Multi-Axis Manufacturing](https://arxiv.org/abs/2409.02115) | 2024 | `Harabin-2024-NeuralAccessibility.pdf` |
| 17 | Hart | [Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf) | 1996 | `Hart-1996-SphereTracing.pdf` |
| 18 | Hasegawa, Rosso, Tsuzuki | [Interactive CNC simulation using distance fields](https://doi.org/10.1080/0951192X.2018.1481298) | 2018 | `Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf` |
| 19 | Ibaraki, Ikeda, Yamaji, Matsubara, Kakino, Nishida | [Constant Engagement Tool Path Generation for Two-dimensional End Milling](https://mecdes.hiroshima-u.ac.jp/~ibaraki.h0523/pubs/papers/jusfa04_ibaraki.pdf) | 2004 | `Ibaraki-2004-ConstantEngagement2D.pdf` |
| 20 | Jacobson, Kavan, Sorkine-Hornung | [Robust Inside-Outside Segmentation using Generalized Winding Numbers](https://igl.ethz.ch/projects/winding-number/) | 2013 | `Jacobson-2013-GeneralizedWindingNumbers.pdf` |
| 21 | Jacso, Matyasi, Szalay | [The fast constant engagement offsetting method for generating milling tool paths](https://link.springer.com/article/10.1007/s00170-019-03834-8) | 2019 | `Jacso-2019-FastConstantEngagementOffsetting.pdf` |
| 22 | Johnson, Cohen | [Distance Extrema for Spline Models Using Tangent Cones](https://users.cs.utah.edu/~dejohnso/GraphicsInterface2005_splinecones.pdf) | 2005 | `Johnson-2005-DistanceExtremaTangentCones.pdf` |
| 23 | Ju, Losasso, Schaefer, Warren | [Dual Contouring of Hermite Data](https://www.cs.wustl.edu/~taoju/research/dualContour.pdf) | 2002 | `Ju-2002-DualContouringHermiteData.pdf` |
| 24 | Kabaldin, Shatagin | [Artificial Intelligence and Cyberphysical Machining Systems in Digital Production](https://doi.org/10.3103/S1068798X20040115) | 2020 | `Kabaldin-2020-AIAndCyberphysicalMachining.pdf` |
| 25 | Karakoç | [A Toolpath Generator Based on Signed Distance Fields and Clustering Algorithms for Optimized Additive Manufacturing](https://acris.aalto.fi/ws/portalfiles/portal/163440654/jmmp-08-00199.pdf) | 2024 | `Karakoc-2024-SDFToolpathGeneratorAM.pdf` |
| 26 | Karras | [Maximizing Parallelism in the Construction of BVHs, Octrees, and k-d Trees](https://research.nvidia.com/sites/default/files/pubs/2012-06_Maximizing-Parallelism-in/karras2012hpg_paper.pdf) | 2012 | `Karras-2012-ParallelBVHConstruction.pdf` |
| 27 | Keeter | [Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces](https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf) | 2020 | `Keeter-2020-MassivelyParallelRendering.pdf` |
| 28 | Keeter | [Implicit kernels for solid modeling](https://www.mattkeeter.com/research/kernels.pdf) (talk slides) | 2018 | `Keeter-ImplicitKernelsSolidModeling.pdf` |
| 29 | Kobbelt, Botsch, Schwanecke, Seidel | [Feature Sensitive Surface Extraction from Volume Data](https://www.graphics.rwth-aachen.de/media/papers/feature1.pdf) | 2001 | `Kobbelt-2001-FeatureSensitiveSurfaceExtraction.pdf` |
| 30 | Koch, Matveev, Jiang, Williams and others | [ABC: A Big CAD Model Dataset For Geometric Deep Learning](https://arxiv.org/abs/1812.06216) | 2019 | `Koch-2019-ABCDataset.pdf` |
| 31 | Krishnamurthy, Khardekar, McMains, Haller, Elber | [Performing Efficient NURBS Modeling Operations on the GPU](https://mcmains.me.berkeley.edu/pubs/TVCG09krishnamurthyMcMainsEtAl.pdf) | 2009 | `Krishnamurthy-2009-NURBSModelingOperationsGPU.pdf` |
| 32 | Kurfess, Silberglied, Lynn, Saleeby, Tucker, Saldana | [Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies](https://par.nsf.gov//servlets/purl/10064948) | 2018 | `Kurfess-2018-VoxelCNCCompressor.pdf` |
| 33 | Liu, Zhao, Sun, Yue | [Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces](https://arxiv.org/abs/2005.07823) | 2020 | `Liu-2020-InspectionPathPlanning.pdf` |
| 34 | Miers, Tucker, Kurfess, Saldana | [Voxel-Based Modeling of Transient Material Removal in Machining](https://par.nsf.gov/servlets/purl/10327432) | 2021 | `Miers-VoxelTransientMaterialRemoval.pdf` |
| 35 | Museth | [NanoVDB: A GPU-Friendly and Portable VDB Data Structure for Real-Time Rendering and Simulation](https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf) | 2021 | `Museth-2021-NanoVDB.pdf` |
| 36 | Pei | [Witnessed Boolean Contracts: Sound Local Distance Guarantees for Approximate Implicit CSG](https://arxiv.org/abs/2610.39650) | 2026 | `Pei-2026-WitnessedBooleanContracts.pdf` |
| 37 | Peternell, Pottmann, Steiner, Zhao | [Swept Volumes](https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf) | 2005 | `Peternell-2005-SweptVolumes.pdf` |
| 38 | Pujol, Chica | [Triangle Influence Supersets for Fast Distance Computation](https://diglib.eg.org/bitstream/handle/10.1111/cgf14861/v42i6_40_14861.pdf) | 2023 | `Pujol-2023-TriangleInfluenceSupersets.pdf` |
| 39 | Qu, Huang, Guo, Sun, Lyu, Dai, Yam, Fang | [INF-3DP: Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing](https://arxiv.org/abs/2509.05345) | 2025 | `Qu-2025-INF3DP.pdf` |
| 40 | Saye | [High-Order Quadrature Methods for Implicitly Defined Surfaces and Volumes in Hyperrectangles](https://math.lbl.gov/saye/96629.pdf) | 2015 | `Saye-2015-ImplicitQuadrature.pdf` |
| 41 | Schnös, Hartmann, Obst, Glashagen | [GPU accelerated voxel-based machining simulation](https://link.springer.com/article/10.1007/s00170-021-07001-w) | 2021 | `Schnoes-2021-GPUVoxelMachiningSimulation.pdf` |
| 42 | Sellán, Aigerman, Jacobson | [Swept Volumes via Spacetime Numerical Continuation](https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf) | 2021 | `Sellan-2021-SweptVolumesSpacetime.pdf` |
| 43 | Shapiro | [Semi-Analytic Geometry with R-Functions](https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf) | 2007 | `Shapiro-2007-SemiAnalyticGeometryRFunctions.pdf` |
| 44 | Shen, Xu, Qi, Zhang, Ding | [Topology-Preserving Scalar Field Optimization for Boundary-Conforming Spiral Toolpaths on Multiply Connected Freeform Surfaces](https://arxiv.org/abs/2512.22502) | 2025 | `Shen-2025-SpiralToolpathsScalarField.pdf` |
| 45 | Sifakis, Williams, Horvath, Sawhney, Harris, Swartz, Museth | [Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB](https://arxiv.org/abs/2611.08665) | 2026 | `Sifakis-2026-DynamicGPUSparseGridsNanoVDB.pdf` |
| 46 | Snyder | [Interval Analysis for Computer Graphics](https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf) | 1992 | `Snyder-1992-IntervalAnalysis.pdf` |
| 47 | Spainhour, Weiss | [Robust Containment Queries over Collections of Trimmed NURBS Surfaces via Generalized Winding Numbers](https://arxiv.org/abs/2504.11435) | 2025 | `Spainhour-2025-WindingNumbersTrimmedNURBS.pdf` |
| 48 | Spainhour, Whitlock, Weiss | [Spatially Accelerated Winding Numbers for Curved Geometry](https://arxiv.org/abs/2605.19200) | 2026 | `Spainhour-2026-WindingNumbersCurvedGeometry.pdf` |
| 49 | Sullivan, Erdim, Perry, Frisken | [High Accuracy NC Milling Simulation Using Composite Adaptively Sampled Distance Fields](https://merl.com/publications/docs/TR2012-025.pdf) | 2012 | `Sullivan-2012-CompositeADFMilling.pdf` |
| 50 | von Dziegielewski, Erbes, Schömer | [Conservative Swept Volume Boundary Approximation](https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf) | 2010 | `vonDziegielewski-2010-ConservativeSweptVolume.pdf` |
| 51 | Wang, Zhang, Zhang, Zeng, Yu, Xu, Xu, Gao | [Implicit Swept Volume SDF: Enabling Continuous Collision-Free Trajectory Generation for Arbitrary Shapes](https://arxiv.org/abs/2405.00362) | 2024 | `Wang-2024-ImplicitSweptVolumeSDF.pdf` |
| 52 | Wang, Yang, Chen, Xin, Tu, Wang | [Swept Volume Computation with Enhanced Geometric Detail Preservation](https://arxiv.org/abs/2509.09325) | 2025 | `Wang-2025-SweptVolumeDetailPreservation.pdf` |
| 53 | Zhang, Jayaraman, Xu, Furukawa | [B-Rep Distance Functions (BR-DF)](https://arxiv.org/abs/2511.14870) | 2025 | `Zhang-2025-BRepDistanceFunctions.pdf` |

## Not obtained yet

| Authors | Title | Year | Link |
|---|---|---|---|
| Dekkers, van Overveld, Golsteijn | Combining CSG modeling with soft blending using Lipschitz-based implicit surfaces | 2004 | https://doi.org/10.1007/s00371-002-0198-3 |
| Farjana, Han | Mechanisms of Persistent Identification of Topological Entities in CAD Systems: A Review | 2018 | https://doi.org/10.1016/j.aej.2018.01.007 |
| Kurfess et al. | Converting Multi-Axis Machine Tools into Subtractive 3D Printers by using Intelligent Discrete Geometry Data Structures (slide deck) | not given | https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf |
| Van Hook | Real-time shaded NC milling display | 1986 | https://doi.org/10.1145/15886.15887 |

## Named with the roadmap of 2026-12-10, not obtained yet

Nine documents that the engineering roadmap of 22 items draws on
([docs/ROADMAP.md](../../docs/ROADMAP.md)). None has been fetched or read here. Eight are cited
from their record at the publisher or on arXiv, checked on 2026-12-10. For Kensler 2006 no such
record was found. What the roadmap plans from them is a plan, not a finding
([docs/OPEN_QUESTIONS.md](../../docs/OPEN_QUESTIONS.md), D4).

| Authors | Title | Year | Link |
|---|---|---|---|
| Duff | Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry | 1992 | https://doi.org/10.1145/142920.134027 |
| Fayolle, Maltsev | PyFRep: Shape Modeling with Differentiable Function Representation | 2025 | https://arxiv.org/abs/2504.14216 |
| Huang, Yu, Chen, Geiger, Gao | 2D Gaussian Splatting for Geometrically Accurate Radiance Fields | 2024 | https://arxiv.org/abs/2403.17888 |
| Kensler | Ray Tracing CSG Objects Using Single Hit Intersections | 2006 | none: the paper is no longer online at its first address |
| Knoll, Hijazi, Kensler, Schott, Hansen, Hagen | Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic | 2009 | https://doi.org/10.1111/j.1467-8659.2008.01189.x |
| Mark, McMillan, Bishop | Post-Rendering 3D Warping | 1997 | https://doi.org/10.1145/253284.253292 |
| Müller, Evans, Schied, Keller | Instant Neural Graphics Primitives with a Multiresolution Hash Encoding | 2022 | https://arxiv.org/abs/2201.05989 |
| Roth | Ray Casting for Modeling Solids | 1982 | https://doi.org/10.1016/0146-664X%2882%2990169-1 |
| Sharp, Jacobson | Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis | 2022 | https://arxiv.org/abs/2202.02444 |
