# References: prior art, what fieldgeom takes from it, and where it differs

For each source this page says what fieldgeom adopts, whether that is in use today or planned, and
where fieldgeom goes another way. Step names such as P3 and #8 are those of the
[roadmap](ROADMAP.md).

Three pages hold the references, each with its own job:

- This page: adopted and differing points, by topic.
- [research/references/README.md](../research/references/README.md): every document of the reading
  list with a link to where it can be read. The PDF files are not in the repository.
- [refs/READING_LIST.md](refs/READING_LIST.md): our notes on each document, and how far it was
  read.

Nothing here is copied from a source. The notes are in our own words.

**Read by us?** "Reading list" means the document is in the reading list, with notes that say how
far it was read. "Not read" means it could not be fetched yet: it is cited from its title, its
record at the publisher and what other papers say of it. What is planned from such a source is a
plan, not a finding.

## 1. Interval and affine evaluation of implicit surfaces, and proofs about topology

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Snyder, J. M. (1992). [Interval Analysis for Computer Graphics](https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf). ACM SIGGRAPH Computer Graphics 26(2), 121-130 | **In use:** range functions as the one interface for bounds, and branch and bound as the template for certified queries ([ARCHITECTURE.md](ARCHITECTURE.md), sections 6.2, 6.3 and 15). **Planned, #18:** isolating roots with intervals, and the test that `0` is not in `grad f([X])`, to prove a surface free of pinches | Ranges are taken per whole leaf (a primitive or an imported solid), and a second range from the rate of change is intersected with them | Reading list, re-read |
| Duff, T. (1992). [Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry](https://doi.org/10.1145/142920.134027). ACM SIGGRAPH Computer Graphics 26(2), 131-138 | Named by the owner as the founding account of subdividing CSG with intervals and of pruning space by them. Culling by ranges is **in use** (sections 6.3 and 7.2). Its method was taken from Snyder 1992 and Keeter 2020, not from this paper | Culling here is value-preserving: something is dropped only when a range proves it cannot win ([DECISIONS.md](DECISIONS.md), N7) | Not read: it could not be fetched yet ([refs/MISSING.md](refs/MISSING.md)) |
| Knoll, A., Hijazi, Y., Kensler, A., Schott, M., Hansen, C., Hagen, H. (2009). [Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic](https://doi.org/10.1111/j.1467-8659.2008.01189.x). Computer Graphics Forum 28(1), 26-40 | **Planned, #8 (Plan A):** reduced affine arithmetic along a ray segment, three numbers a value, to keep ranges from blowing up where a variable occurs many times, on blends and patches of higher order | The paper leaves outward rounding out on purpose, so its ranges hold in exact arithmetic only. Here they count as bounds only with the directed rounding of #3. Its hit is a short piece of the ray that cannot exclude zero, not a proven surface, so such a hit is not shown as certified. Square roots in affine form were not reliable in float32 on its GPU, and our distance kernels are full of them. Whether it pays is settled by the shootout of #8 | Reading list, skimmed |
| Sharp, N., Jacobson, A. (2022). [Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis](https://arxiv.org/abs/2202.02444). ACM Transactions on Graphics 41(4), Article 107 | **Planned:** its volume and inertia from cells proven inside, with the unknown cells bounding the error, as the precedent for #16. Affine forms where a coordinate occurs many times (#8). Its answer over a box (inside, outside, unknown) is the scheme **in use** here from Snyder 1992, and it is independent support for [DECISIONS.md](DECISIONS.md), X3: a step along a ray only when a range over the whole step excludes zero | No neural weights (X8). The leaves are exact CAD primitives and faces, on which plain intervals are tight. Its guarantee is of another kind: an answer is right for some surface within a small distance of the true one, and floating-point rounding is not treated. Here an answer is a distance with an error bound and a status | Reading list, skimmed |
| Pei (2026). [Witnessed Boolean Contracts](https://arxiv.org/abs/2610.39650). Preprint | **In use:** the idea of a certificate per query that may answer "unknown" (section 6.2) | The witness check here is our own derivation for any tree of `min` and `max` with exact leaves. The preprint proves hard union only | Reading list |

## 2. Implicit compilers, pruning of tapes over space, and tracing a surface directly

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Keeter, M. J. (2020). [Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces](https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf). ACM Transactions on Graphics 39(4). With the open-source projects [libfive](https://libfive.com), [MPR](https://github.com/mkeeter/mpr) and [Fidget](https://github.com/mkeeter/fidget) | **In use:** the rule for pruning by intervals, a simpler program for each region, and a wide, shallow hierarchy on the GPU (section 15). **Planned, #8:** the same pruning over the tiles of a screen | An instruction of our tape is a whole primitive or a whole imported solid, not one arithmetic operation, so identity and nearest points stay attached (N2). Added on top: STEP read directly, a face on every answer, and a status that tells an exact distance from a lower bound | The paper: reading list. The source of libfive and Fidget: not reviewed ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), D3) |
| Hart, J. C. (1996). [Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf). The Visual Computer 12(10), 527-545 | **In use:** the classical rules for when a field bounds the distance, in the table of distance classes (section 15). **Planned, #8:** the radius of a pixel's cone along the ray, `r(t) = t * tan(theta_pixel)`, to smooth the rim of a hole seen at a grazing angle | A step is safe only by a bound that holds over the whole step, never by the gradient at one point ([DECISIONS.md](DECISIONS.md), X3). Today's ray steps by what the field certifies as free | Reading list, skimmed |

## 3. Rays through CSG in closed form: spans and single hits

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Roth, S. D. (1982). [Ray Casting for Modeling Solids](https://doi.org/10.1016/0146-664X%2882%2990169-1). Computer Graphics and Image Processing 18(2), 109-144 | **Planned, #8 (Plan A), as one of two ways to combine leaves along a ray:** the exact set algebra of spans `[t_enter, t_exit]`, for planes and quadrics, with no marching | Spans would carry the face and the status of every hit. Faces that have no closed form go through interval evaluation. What is known of the paper here is second-hand, from Kensler 2006 | Not read: it could not be fetched yet ([refs/MISSING.md](refs/MISSING.md)) |
| Kensler, A. (2006). [Ray Tracing CSG Objects Using Single Hit Intersections](http://xrt.wikidot.com/local--files/doc:csg/CSG.pdf). A note of three pages, dated 10 April 2006 | **Planned, #8 (Plan A), as the other way:** each solid is asked only for its nearest hit beyond a given distance, each hit is classed as entering, leaving or missing, and a table per Boolean says what to do next. Nothing is stored or sorted along the ray, which suits a GPU thread | It is the alternative to ray spans, not a form of them. Its condition is closed solids that do not pass through themselves, which the 10 coil springs of the P6 census do not meet. It treats two operands, and our `min` and `max` take many. Its printed tables hold errors, by [a later account](http://xrt.wikidot.com/doc:csg), so they would be derived again and tested against the field | Reading list, read |
| [BRL-CAD](https://github.com/BRL-CAD/brlcad) | **Planned, #8:** the precedent for intersecting rays with Booleans of mechanical solids analytically | As for Roth | Not reviewed, not run |

## 4. Occupancy structures on the GPU, and oriented surface primitives

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Müller, T., Evans, A., Schied, C., Keller, A. (2022). [Instant Neural Graphics Primitives with a Multiresolution Hash Encoding](https://arxiv.org/abs/2201.05989). ACM Transactions on Graphics 41(4), Article 102 | **Planned, #8:** compact occupancy masks of one bit a cell at several scales, to skip empty space | No hash-grid network and no density fog (X8). The paper's bits are estimates from random samples. Here a bit is cleared only when a certified range proves the cell empty. Refilling only the boxes that an edit changed is not in the paper: it is the plan's own design | Reading list, skimmed |
| Huang, B., Yu, Z., Chen, A., Geiger, A., Gao, S. (2024). [2D Gaussian Splatting for Geometrically Accurate Radiance Fields](https://arxiv.org/abs/2403.17888). ACM SIGGRAPH 2024 Conference Papers | **Planned, #8 (Plan B):** oriented discs in the tangent plane, met by a ray in closed form, as the model for surface witnesses that stay correct in perspective | A witness is computed from the exact field, with its error bound and its `Face ID`. It is opaque and lies where the field says. Nothing is trained from photographs. The paper keeps a disc seen edge-on alive with a blur on the screen. Here an outline comes from asking the field again | Reading list, skimmed |
| Mark, W. R., McMillan, L., Bishop, G. (1997). [Post-Rendering 3D Warping](https://doi.org/10.1145/253284.253292). Proceedings of the 1997 Symposium on Interactive 3D Graphics, 7-16 | **Not adopted.** It is the baseline that was ruled out: warping rendered depth images to new views ([DECISIONS.md](DECISIONS.md), X1) | Where a surface comes into view that no rendered image holds, a warped image has nothing to show. The paper names the artefact itself, "rubber sheets" from the edge of a near object to the background, gives remedies and calls its result an approximation. Its guarantee covers one convex occluder. Witnesses in object space (Plan B) and direct evaluation (Plan A) do not have that gap | Reading list, skimmed |

## 5. Geometry as code, relations between bodies, and differentiable function representation

| Source | Adopted | Where fieldgeom differs | Read by us? |
|---|---|---|---|
| Courter, B. ([blakecourter.com](https://www.blakecourter.com/)): [Geometry as Code](https://www.blakecourter.com/2026/02/07/geometry-as-code.html) (2026), [Agentic Engineering](https://www.blakecourter.com/2025/01/20/agentic-engineering.html) (2025), [Differentiable Engineering](https://www.blakecourter.com/2024/04/12/differential-engineering.html) (2024), [LOOP and VEER: the Dawn of Surface Field Modelers](https://www.blakecourter.com/2026/03/03/loop-veer.html) (2026), and unit gradient fields (UGFs). [Gradient Control Laboratories](https://www.gradientcontrol.com/) and [omega-core](https://github.com/Gradient-Control-Laboratories/omega-core) | **Planned:** primitives in a canonical form without seams (#4). Authoring in Python over a clean intermediate format (#5, #20). Fields that relate several bodies: clearance, wall thickness, what a process can reach (#11). Process data kept apart from geometry (#6). Hooks that a machine can verify, for CAD driven by agents | fieldgeom starts from STEP: every answer keeps the face and the assembly occurrence it came from, and says whether it is a certified distance or a lower bound. Its target is measuring and the safety of CNC programs. See the note under this table for what was and was not checked | Pages read on 2026-12-10, see the note. Nothing was run |
| Gupta, S. K., Regli, W. C., Das, D. and Nau, D. S.: [Automated manufacturability analysis: a survey](https://www.cs.umd.edu/~nau/papers/gupta1997automated.pdf), Research in Engineering Design 9(3), 1997. And the public design checklists of machining services for CNC milling ([Hubs](https://www.hubs.com/knowledge-base/how-design-parts-cnc-machining/), [Xometry](https://xometry.com/resources/machining/10-tips-improve-cad-cnc-design), [Protolabs](https://www.protolabs.com/en-gb/resources/design-for-machining-toolkit/), [Fast Radius](https://fastradius.com/resources/cnc-machining-design-checklist/)) | **Planned:** which kinds of requirement a milled design is checked for first (#34): inside corner radius against the tool, wall thickness, the depth of a pocket against its width, the depth of a hole against its diameter, and what a tool can reach | The checklists give limits as rules of thumb, and they differ from one to the next. fieldgeom fixes no limit: a requirement names its own, and the answer is yes or no only where a bound proves it. The survey sorts systems into those that check rules and those that build a plan for making the part: #34 is of the first sort | Search summaries only, on 2026-12-11: a quick pass asked for by the owner. The survey itself and the checklists were not read in full. Nothing was run |
| Fayolle, P.-A., Maltsev, E. A. (2025). [PyFRep: Shape Modeling with Differentiable Function Representation](https://arxiv.org/abs/2504.14216). arXiv preprint 2504.14216 | **Planned, #21:** derivatives in space, `grad_x f`, kept apart from sensitivities to the parameters of a shape, `df / dtheta`, so that fitting parameters stays well posed on shapes with sharp creases | The derivatives would come with bounds, and the fitted part keeps its faces. The paper uses POSITIVE inside, the opposite of ours. Its fit minimises the raw value of the field. Here the residual would be the certified distance with its status. It differentiates through the whole tree, which X4 rules out for the GPU kernels | Reading list, read |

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
| Support functions of convex bodies | **In use since Phase 2, milestone 2 (C2):** a stage of a tool lies behind every plane that its support function gives, so the distance to such a plane is a lower end of the distance to the stage, inside the stage as well (`stage_support`). It bounds a slanted move from below. **Planned, #15:** the tangent cutter location for a spun cutter profile in closed form, from the first derivative of the surface | Two planes, one from each side of the least along a move, are weighted so that their mean does not fall along the move. Every cutter location of #15 is checked against the whole field of the part afterwards | Classical |
| Trees of bounding boxes, and a search that goes to the nearer branch first and drops a branch whose box is farther than the best answer so far. Clark, J. H. (1976). Hierarchical Geometric Models for Visible Surface Algorithms. Communications of the ACM 19(10), 547-554. Roussopoulos, N., Kelley, S., Vincent, F. (1995). Nearest Neighbor Queries. Proceedings of ACM SIGMOD 1995, 71-79 | **In use since Phase 2, milestone 2 (C2):** the index of the moves of a tool and its walk (`sweep/move_index.h`) | The lower end of every answer is raised to what its own box says, and ties are named by a fixed rule, so the search changes no bit of the answer. A box is rounded by the corner radius of the tool, and it bounds the signed distance inside itself as well as outside | Not read. Both are techniques in common use, cited from their titles |
| A number carried as two floating-point numbers whose sum it is. Dekker, T. J. (1971). A Floating-Point Technique for Extending the Available Precision. Numerische Mathematik 18, 224-242 | **In use:** a point as two float32 numbers from a centre, in the formulas of designs on the GPU (`prim/formula.h`), and in the float32 kernel of the swept solid since Phase 2, milestone 2, where the start of every move is kept the same way | Only the first subtraction is done on the pairs. After it every number is a range with outward rounding, so the bound that is stated is true | Not read. Cited from its title |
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
- CSG along a ray from nearest hits alone: Kensler 2006;
- a certificate per query that may say "unknown": Pei 2026;
- the sign from the nearest face, edge or vertex: Bærentzen and Aanæs 2005;
- dual contouring: Ju and others 2002;
- the swept field of a tool as the least distance to the tool over its motion, seen from the
  tool's frame, and the cusp between two passes as the test of it: Sullivan and others 2012
  (in use since Phase 2, milestone 1, for straight moves; [ARCHITECTURE.md](ARCHITECTURE.md),
  sections 8 and 15);
- the distance to a box with a rounded corner in closed form, used for one stage of a tool in
  `(r, z)`: a formula in common use in graphics, known from I. Quilez's pages on distance
  functions. It was written from the formula as commonly stated; the page was not fetched for
  this step;
- a tree of bounding boxes searched nearest first, for the index of the moves (Clark 1976;
  Roussopoulos and others 1995), and the support function of a convex body, for the planes a
  stage of a tool lies behind: both in use since Phase 2, milestone 2;
- geometry as code and fields that relate engineering bodies: Courter and Gradient Control
  Laboratories.

**fieldgeom's own** is their combination, and what it is combined for:

1. Every answer says whether it is a certified distance or only a lower bound, so the field can be
   used to measure. Implemented & Measured.
2. The face and the assembly occurrence of the STEP file are carried through the field. Implemented
   & Measured. Since Phase 2, milestone 1, a surface that a tool cut names its move and the zone
   of the tool: Implemented & Measured on the float64 reference
   ([reports/PHASE_2_M1.md](reports/PHASE_2_M1.md)). Blends are planned (#1).
3. STEP faces are evaluated as the file states them, analytic and freeform, with no voxels and no
   triangles in between. Implemented & Measured.
4. Tools calibrated on the shop floor, and G-code certified against them before the machine runs.
   Planned (#13, #14).

How far each of these is new against libfive and nTop in detail has not been reviewed (D3).

## Citations corrected

Against the citations as the owner first gave them on 2026-12-10:

- Mark, McMillan and Bishop 1997: the paper at the symposium is titled "Post-Rendering 3D Warping".
  "Post-Rendering 3D Image Warping" is the title of Mark's dissertation of 1999.
- Kensler 2006: the note carries no report series and no number. It was named as a precedent for
  ray spans. Read, it is the alternative to them (section 3).
- Müller and others 2022: the occupancy grids are in the paper. Updating only the boxes that an
  edit changed is not (section 4).
- Duff 1992: the publisher's record gives the title without its first "and". Which form the paper
  prints was not checked, because the paper could not be fetched.
- The count of public files: 1,588 is the set of step 2. The comparison with Open CASCADE ran on
  1,490 of them, the 745 before and after pairs of the BenchCAD edit set, at 26,956,671 points.
