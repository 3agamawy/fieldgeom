# References: prior art, what fieldgeom takes from it, and where it differs

Added on 2026-12-10 with the [engineering roadmap](ROADMAP.md). For each source this page says
what fieldgeom adopts, whether that is in use today or planned, and where fieldgeom goes another
way. Item numbers such as #8 are those of the roadmap.

Three pages hold the references, each with its own job:

- This page: adopted and differing points, by topic.
- [research/references/README.md](../research/references/README.md): every document of the reading
  list with a link to where it can be read. The PDF files are not in the repository.
- [refs/READING_LIST.md](refs/READING_LIST.md): our notes on each document, and how far it was
  read.

Nothing here is copied from a source. The notes are in our own words.

**Read by us?** "Reading list" means the document is in the reading list, with notes. "Not read"
means it is cited from its title, its record at the publisher or on arXiv, and the owner's notes of
2026-12-10, and has not been obtained or read here yet. What is planned from such a source is a plan, not a finding.

## 1. Interval and affine evaluation of implicit surfaces, and proofs about topology

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Snyder, J. M. (1992). [Interval Analysis for Computer Graphics](https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf). ACM SIGGRAPH Computer Graphics 26(2), 121-130 | **In use:** range functions as the one interface for bounds, and branch and bound as the template for certified queries ([ARCHITECTURE.md](ARCHITECTURE.md), sections 6.2, 6.3 and 15). **Planned, #18:** isolating roots with intervals, and the test that `0` is not in `grad f([X])`, to prove a surface free of pinches | Ranges are taken per whole leaf (a primitive or an imported solid), and a second range from the rate of change is intersected with them | Reading list, re-read |
| Duff, T. (1992). [Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry](https://doi.org/10.1145/142920.134027). ACM SIGGRAPH Computer Graphics 26(2), 131-138 | Named in the roadmap as the founding account of subdividing CSG with intervals and of pruning space by them. Culling by ranges is **in use** (sections 6.3 and 7.2). Its method was taken from Snyder 1992 and Keeter 2020, not from this paper | Culling here is value-preserving: something is dropped only when a range proves it cannot win ([DECISIONS.md](DECISIONS.md), N7) | Not read |
| Knoll, A., Hijazi, Y., Kensler, A., Schott, M., Hansen, C., Hagen, H. (2009). [Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic](https://doi.org/10.1111/j.1467-8659.2008.01189.x). Computer Graphics Forum 28(1), 26-40 | **Planned, #8 (Plan A):** reduced affine arithmetic along a ray segment, to keep intervals from blowing up where a variable occurs many times, on blends and patches of higher order | Not decided before the shootout of #8 | Not read |
| Sharp, N., Jacobson, A. (2022). [Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis](https://arxiv.org/abs/2202.02444). ACM Transactions on Graphics 41(4) | **Planned:** how to propagate tight ranges through a general graph of operations | No neural weights ([DECISIONS.md](DECISIONS.md), X8). The leaves are exact CAD primitives and faces, and the bounds are certified for measuring | Not read |
| Pei (2026). [Witnessed Boolean Contracts](https://arxiv.org/abs/2610.39650). Preprint | **In use:** the idea of a certificate per query that may answer "unknown" (section 6.2) | The witness check here is our own derivation for any tree of `min` and `max` with exact leaves. The preprint proves hard union only | Reading list |

## 2. Implicit compilers, pruning of tapes over space, and tracing a surface directly

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Keeter, M. J. (2020). [Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces](https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf). ACM Transactions on Graphics 39(4). With the open-source projects [libfive](https://libfive.com), [MPR](https://github.com/mkeeter/mpr) and [Fidget](https://github.com/mkeeter/fidget) | **In use:** the rule for pruning by intervals, a simpler program for each region, and a wide, shallow hierarchy on the GPU (section 15). **Planned, #8:** the same pruning over the tiles of a screen | An instruction of our tape is a whole primitive or a whole imported solid, not one arithmetic operation, so identity and nearest points stay attached (N2). Added on top: STEP read directly, a face on every answer, and a status that tells an exact distance from a lower bound | The paper: reading list. The source of libfive and Fidget: not reviewed ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), D3) |
| Hart, J. C. (1996). [Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf). The Visual Computer 12(10), 527-545 | **In use:** the classical rules for when a field bounds the distance, in the table of distance classes (section 15). **Planned, #8:** the radius of a pixel's cone along the ray, `r(t) = t * tan(theta_pixel)`, to smooth the rim of a hole seen at a grazing angle | A step is safe only by a bound that holds over the whole step, never by the gradient at one point ([DECISIONS.md](DECISIONS.md), X3). Today's ray steps by what the field certifies as free | Reading list, skimmed |

## 3. Ray spans through CSG, in one dimension and in closed form

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Roth, S. D. (1982). [Ray Casting for Modeling Solids](https://doi.org/10.1016/0146-664X%2882%2990169-1). Computer Graphics and Image Processing 18(2), 109-144 | **Planned, #8 (Plan A):** the exact set algebra of spans `[t_enter, t_exit]` along a ray, for planes and quadrics, with no marching | Spans would carry the face and the status of every hit. Faces that have no closed form go through interval evaluation | Not read |
| [BRL-CAD](https://github.com/BRL-CAD/brlcad), and Kensler, A. (2006). Ray Tracing CSG Objects Using Single Hit Intersections. Short paper | **Planned, #8:** the precedent for intersecting rays with Booleans of mechanical solids analytically | As for Roth | Not read. The paper is no longer online at its first address. [A later account of it](http://xrt.wikidot.com/doc:csg) notes corrections to its tables |

## 4. Occupancy structures on the GPU, and oriented surface primitives

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Müller, T., Evans, A., Schied, C., Keller, A. (2022). [Instant Neural Graphics Primitives with a Multiresolution Hash Encoding](https://arxiv.org/abs/2201.05989). ACM Transactions on Graphics 41(4) | **Planned, #8:** compact occupancy masks of one bit at several scales, to skip empty space and to update only the boxes an edit changed | No hash-grid network and no density fog (X8). Occupancy is derived from certified ranges of the field | Not read |
| Huang, B., Yu, Z., Chen, A., Geiger, A., Gao, S. (2024). [2D Gaussian Splatting for Geometrically Accurate Radiance Fields](https://arxiv.org/abs/2403.17888). ACM SIGGRAPH 2024 Conference Papers | **Planned, #8 (Plan B):** oriented discs in the tangent plane, met by a ray in closed form, as the model for surface witnesses that stay correct in perspective | A witness is computed from the exact field, with its error bound and its `Face ID`. Nothing is trained from photographs | Not read |
| Mark, W. R., McMillan, L., Bishop, G. (1997). [Post-Rendering 3D Warping](https://doi.org/10.1145/253284.253292). Proceedings of the 1997 Symposium on Interactive 3D Graphics, 7-16 | **Not adopted.** It is the baseline that was ruled out: warping rendered depth images to new views ([DECISIONS.md](DECISIONS.md), X1) | Where a surface comes into view that no rendered image holds, a warped image has nothing to show. On the rim of a bore that stretches the picture. Witnesses in object space (Plan B) and direct evaluation (Plan A) do not have that gap | Not read |

## 5. Geometry as code, relations between bodies, and differentiable function representation

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Courter, B. ([blakecourter.com](https://www.blakecourter.com/)): [Geometry as Code](https://www.blakecourter.com/2026/02/07/geometry-as-code.html) (2026), [Agentic Engineering](https://www.blakecourter.com/2025/01/20/agentic-engineering.html) (2025), [Differentiable Engineering](https://www.blakecourter.com/2024/04/12/differential-engineering.html) (2024), [LOOP and VEER: the Dawn of Surface Field Modelers](https://www.blakecourter.com/2026/03/03/loop-veer.html) (2026), and unit gradient fields (UGFs). [Gradient Control Laboratories](https://www.gradientcontrol.com/) and [omega-core](https://github.com/Gradient-Control-Laboratories/omega-core) | **Planned:** primitives in a canonical form without seams (#4). Authoring in Python over a clean intermediate format (#5, #20). Fields that relate several bodies: clearance, wall thickness, what a process can reach (#11). Process data kept apart from geometry (#6). Hooks that a machine can verify, for CAD driven by agents | fieldgeom starts from STEP: every answer keeps the face and the assembly occurrence it came from, and says whether it is a certified distance or a lower bound. Its target is measuring and the safety of CNC programs. See the note under this table for what was and was not checked | Pages read on 2026-12-10, see the note. Nothing was run |
| Fayolle, P.-A., Maltsev, E. A. (2025). [PyFRep: Shape Modeling with Differentiable Function Representation](https://arxiv.org/abs/2504.14216). arXiv preprint 2504.14216 | **Planned, #21:** derivatives in space, `grad_x f`, kept apart from sensitivities to the parameters of a shape, `df / dtheta`, so that fitting parameters stays well posed on shapes with sharp creases | The derivatives would come with bounds, and the fitted part keeps its faces | Not read |

**What was checked on 2026-12-10, from public pages only.** The four posts exist under the titles
given. The third is listed as "Differentiable Engineering" in GCL's news, and its address reads
"differential-engineering". The README of omega-core calls it the standalone Go SDK for the
Geometric Shape Language, under the MIT licence, and names a "certified spatial and interval
evaluator". It mentions no STEP or B-rep import and no face identity. GCL's site lists LOOP as a
3D CAD/CAM application of VARIANT3D, and VEER as geodesic toolpathing software of Rapid Liquid
Print. What omega-core's certificate covers, and how it treats a distance that is only a bound,
was not examined. So this page claims no difference from it on those two points.

## 6. Calculus for CAD and CAM, contouring, baselines for measuring, and tool standards

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Ju, T., Losasso, F., Schaefer, S., Warren, J. (2002). [Dual Contouring of Hermite Data](https://www.cs.wustl.edu/~taoju/research/dualContour.pdf). ACM Transactions on Graphics 21(3), 339-346 | **In use:** the display mesh is dual contouring on an octree ([DECISIONS.md](DECISIONS.md), V2). **Planned, #12:** for utility and export meshes | The octree is refined by the smooth pieces of the shape, and every triangle is checked against the field (V3). Planned: where the corners of a cell lie on different `Face ID`s, the vertex comes from the tangent planes of those faces, not from a threshold on normals | Reading list |
| The divergence theorem | **Planned, #16:** volume, mass and inertia of a cell that is certainly inside, in closed form, on an octree pruned by intervals | The result is an interval. The cells the surface passes through set its width | Classical |
| The Reynolds transport theorem | **Planned, #21:** the sensitivity of an integral to a parameter as an integral over `f = 0`, without the bias of a smoothed step | Ruled out instead: integrals over voxels with a smoothed step (X7) | Classical |
| Support functions of convex bodies | **Planned, #15:** the tangent cutter location for a spun cutter profile in closed form, from the first derivative of the surface | Every location is checked against the whole field of the part afterwards | Classical |
| ZOLLER »smile« presetting and measuring machines. ISO 13399 and DIN 4000, the data standards for cutting tools | **Planned, #13:** the measured silhouette of a spun tool in `(r, z)`, its gauge length and its radial runout, as the calibrated half of the tool twin | Nothing is read from a presetter or from these standards yet. What a presetter exports was not checked against a real file. The text of the standards is paywalled and is not copied, as for the STEP standards | Not read |
| [Open CASCADE Technology](https://dev.opencascade.org/) | **In use, in tests and comparisons only:** an outside check of inside and outside, and the other side of the speed comparison ([reports/P2.md](reports/P2.md), [reports/RACE.md](reports/RACE.md)) | It is not part of fieldgeom and nothing links it. The STEP reader is our own | Run here: 7.9.3 through CadQuery 2.8.0 |
| The NIST PMI test cases, the BenchCAD edit set, the SolidCraft reference parts and the STEPcode test files | **In use:** the public STEP files that the measurements run on, 1,588 at step 2 and 1,595 in P6 | None is in the repository ([DECISIONS.md](DECISIONS.md), P9, L14). A script to fetch them is planned (#7) | Used |

## Other systems named in the README's comparison

Only Open CASCADE was run here. The rest is from public material, and the review that the brief
asks for before any claim of a differentiator is still owed for libfive and nTop
([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), D3).

| System | What it is | Checked on 2026-12-10 | Not checked |
|---|---|---|---|
| Parasolid | a commercial B-rep kernel | nothing | everything. It is named as an example of its class |
| libfive | Keeter's library for solid modelling with implicit functions | nothing new | its source, for error bounds and identity (D3) |
| MPR | the GPU implementation that accompanies Keeter 2020 | nothing new. The paper is in the reading list | its source. Not run |
| Fidget | Keeter's Rust library for implicit surfaces | its documentation: simplifying a tape from interval results, a JIT compiler for x86-64 and AArch64, evaluation by point, interval, SIMD and gradient, rendering, meshing. Licence MPL-2.0 | not run. Its source |
| nTop | commercial software for engineering with implicit bodies | its [platform page](https://www.ntop.com/platform/): geometry is held as a mathematical function, standard CAD and mesh formats are read, and STEP, Parasolid, STL and 3MF are written, besides meshes for analysis tools. The page names no bound on a query and no identity of imported CAD faces | how an implicit body becomes a STEP file there. Whether its answers carry certified bounds or the identity of imported CAD faces (D3) |
| omega-core | GCL's SDK, see section 5 | its README | not run |
| BRL-CAD | an open-source CSG modeller with ray tracing | nothing | not run |

## Credit, and what is fieldgeom's own

**Prior art.** The building blocks are not ours:

- evaluating implicit functions on intervals, isolating roots and the non-degeneracy test: Snyder
  1992 and Duff 1992;
- pruning an expression over a spatial hierarchy by interval results: Keeter 2020;
- sphere tracing with Lipschitz bounds: Hart 1996;
- the algebra of ray spans through CSG: Roth 1982 and BRL-CAD;
- a certificate per query that may say "unknown": Pei 2026;
- the sign from the nearest face, edge or vertex: Bærentzen and Aanæs 2005;
- dual contouring: Ju and others 2002;
- geometry as code and fields that relate engineering bodies: Courter and Gradient Control
  Laboratories.

**fieldgeom's own** is their combination, and what it is combined for:

1. Every answer says whether it is a certified distance or only a lower bound, so the field can be
   used to measure. Implemented & Measured.
2. The face and the assembly occurrence of the STEP file are carried through the field. Implemented
   & Measured. Extending this to cuts, tool zones and blends is planned (#1).
3. STEP faces are evaluated as the file states them, analytic and freeform, with no voxels and no
   triangles in between. Implemented & Measured.
4. Tools calibrated on the shop floor, and G-code certified against them before the machine runs.
   Planned (#13, #14).

How far each of these is new against libfive and nTop in detail has not been reviewed (D3).

## Citations corrected against the roadmap as first given

- Mark, McMillan and Bishop 1997: the paper at the symposium is titled "Post-Rendering 3D Warping".
  "Post-Rendering 3D Image Warping" is the title of Mark's dissertation of 1999.
- Kensler 2006: no report series or number could be confirmed for it. It is cited here as a short
  paper.
- The count of public files: 1,588 is the set of step 2. The comparison with Open CASCADE ran on
  1,490 of them, the 745 before and after pairs of the BenchCAD edit set, at 26,956,671 points.
