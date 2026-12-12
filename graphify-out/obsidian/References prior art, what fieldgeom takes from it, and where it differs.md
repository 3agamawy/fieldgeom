---
source_file: "docs/REFERENCES.md"
type: "document"
community: "Community 282"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_282
---

# References: prior art, what fieldgeom takes from it, and where it differs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[REFERENCES_1|docs/REFERENCES.md]]
> **References: prior art, what fieldgeom takes from it, and where it differs**
>
> For each source this page says what fieldgeom adopts, whether that is in use today or planned, and
> where fieldgeom goes another way. Step names such as P3 and #8 are those of the
> [[ROADMAP|roadmap]].
>
> Three pages hold the references, each with its own job:
>
> - This page: adopted and differing points, by topic.
> - [[referencesREADME|research/references/README.md]]: every document of the reading
>   list with a link to where it can be read. The PDF files are not in the repository.
> - [[refsREADING_LIST|refs/READING_LIST.md]]: our notes on each document, and how far it was
>   read.
>
> Nothing here is copied from a source. The notes are in our own words.
>
> **Read by us?** "Reading list" means the document is in the reading list, with notes that say how
> far it was read. "Not read" means it could not be fetched yet: it is cited from its title, its
> record at the publisher and what other papers say of it. What is planned from such a source is a
> plan, not a finding.
>
> **1. Interval and affine evaluation of implicit surfaces, and proofs about topology**
>
> | Source | Adopted | Where fieldgeom differs | Read by us? |
> |---|---|---|---|
> | Snyder, J. M. (1992). [Interval Analysis for Computer Graphics](https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf). ACM SIGGRAPH Computer Graphics 26(2), 121-130 | **In use:** range functions as the one interface for bounds, and branch and bound as the template for certified queries ([[docsARCHITECTURE\|ARCHITECTURE.md]], sections 6.2, 6.3 and 15). **Planned, …
> | Duff, T. (1992). [Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry](https://doi.org/10.1145/142920.134027). ACM SIGGRAPH Computer Graphics 26(2), 131-138 | Named by the owner as the founding account of subdividing CSG with intervals and of pruning space by them. Culling by ranges is **in use** (sections 6.3 and 7.2). Its method was taken from S …
> | Knoll, A., Hijazi, Y., Kensler, A., Schott, M., Hansen, C., Hagen, H. (2009). [Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic](https://doi.org/10.1111/j.1467-8659.2008.01189.x). Computer Graphics Forum 28(1), 26-40 | **Planned, #8 (Plan A):** reduced affine arithmetic along a ray segment, three numbers a value, to keep ranges from blowing up where a variable  …
> | Sharp, N., Jacobson, A. (2022). [Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis](https://arxiv.org/abs/2202.02444). ACM Transactions on Graphics 41(4), Article 107 | **Planned:** its volume and inertia from cells proven inside, with the unknown cells bounding the error, as the precedent for #16. Affine forms where a coordinate occurs many times (#8 …
> | Pei (2026). [Witnessed Boolean Contracts](https://arxiv.org/abs/2610.39650). Preprint | **In use:** the idea of a certificate per query that may answer "unknown" (section 6.2) | The witness check here is our own derivation for any tree of `min` and `max` with exact leaves. The preprint proves hard union only | Reading list |
>
> **2. Implicit compilers, pruning of tapes over space, and tracing a surface directly**
>
> | Source | Adopted | Where fieldgeom differs | Read by us? |
> |---|---|---|---|
> | Keeter, M. J. (2020). [Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces](https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf). ACM Transactions on Graphics 39(4). With the open-source projects [libfive](https://libfive.com), [MPR](https://github.com/mkeeter/mpr) and [Fidget](https://github.com/mkeeter/fidget) | **In use:** the rule for pruning by intervals, a simpler pr …
> | Hart, J. C. (1996). [Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf). The Visual Computer 12(10), 527-545 | **In use:** the classical rules for when a field bounds the distance, in the table of distance classes (section 15). **Planned, #8:** the radius of a pixel's cone along …
>
> **3. Rays through CSG in closed form: spans and single hits**
>
> | Source | Adopted | Where fieldgeom differs | Read by us? |
> |---|---|---|---|
> | Roth, S. D. (1982). [Ray Casting for Modeling Solids](https://doi.org/10.1016/0146-664X%2882%2990169-1). Computer Graphics and Image Processing 18(2), 109-144 | **Planned, #8 (Plan A), as one of two ways to combine leaves along a ray:** the exact set algebra of spans `[t_enter, t_exit]`, for planes and quadrics, with no marching | Spans would carry the face and the status of every hit. Faces tha …
> | Kensler, A. (2006). [Ray Tracing CSG Objects Using Single Hit Intersections](http://xrt.wikidot.com/local--files/doc:csg/CSG.pdf). A note of three pages, dated 10 April 2006 | **Planned, #8 (Plan A), as the other way:** each solid is asked only for its nearest hit beyond a given distance, each hit is classed as entering, leaving or missing, and a table per Boolean says what to do next. Nothing i …
> | [BRL-CAD](https://github.com/BRL-CAD/brlcad) | **Planned, #8:** the precedent for intersecting rays with Booleans of mechanical solids analytically | As for Roth | Not reviewed, not run |
>
> **4. Occupancy structures on the GPU, and oriented surface primitives**
>
> | Source | Adopted | Where fieldgeom differs | Read by us? |
> |---|---|---|---|
> | Müller, T., Evans, A., Schied, C., Keller, A. (2022). [Instant Neural Graphics Primitives with a Multiresolution Hash Encoding](https://arxiv.org/abs/2201.05989). ACM Transactions on Graphics 41(4), Article 102 | **Planned, #8:** compact occupancy masks of one bit a cell at several scales, to skip empty space | No hash-grid network and no density fog (X8). The paper's bits are estimates from ran …
> | Huang, B., Yu, Z., Chen, A., Geiger, A., Gao, S. (2024). [2D Gaussian Splatting for Geometrically Accurate Radiance Fields](https://arxiv.org/abs/2403.17888). ACM SIGGRAPH 2024 Conference Papers | **Planned, #8 (Plan B):** oriented discs in the tangent plane, met by a ray in closed form, as the model for surface witnesses that stay correct in perspective | A witness is computed from the exact fi …
> | Mark, W. R., McMillan, L., Bishop, G. (1997). [Post-Rendering 3D Warping](https://doi.org/10.1145/253284.253292). Proceedings of the 1997 Symposium on Interactive 3D Graphics, 7-16 | **Not adopted.** It is the baseline that was ruled out: warping rendered depth images to new views ([[docsDECISIONS\|DECISIONS.md]], X1) | Where a surface comes into view that no rendered image holds, a warped image …
>
> **5. Geometry as code, relations between bodies, and differentiable function representation**
>
> | Source | Adopted | Where fieldgeom differs | Read by us? |
> |---|---|---|---|
> | Courter, B. ([blakecourter.com](https://www.blakecourter.com/)): [Geometry as Code](https://www.blakecourter.com/2026/02/07/geometry-as-code.html) (2026), [Agentic Engineering](https://www.blakecourter.com/2025/01/20/agentic-engineering.html) (2025), [Differentiable Engineering](https://www.blakecourter.com/2024/04/12/differential-engineering.html) (2024), [LOOP and VEER: the Dawn of Surface Fie …
> | Fayolle, P.-A., Maltsev, E. A. (2025). [PyFRep: Shape Modeling with Differentiable Function Representation](https://arxiv.org/abs/2504.14216). arXiv preprint 2504.14216 | **Planned, #21:** derivatives in space, `grad_x f`, kept apart from sensitivities to the parameters of a shape, `df / dtheta`, so that fitting parameters stays well posed on shapes with sharp creases | The derivatives would com …
>
> *… 91 more lines in the source.*

Open in VS Code: [docs/REFERENCES.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/REFERENCES.md:1)
<!-- context:end -->

## Connections
- [[1. Interval and affine evaluation of implicit surfaces, and proofs about topology]] - `contains` [EXTRACTED]
- [[2. Implicit compilers, pruning of tapes over space, and tracing a surface directly]] - `contains` [EXTRACTED]
- [[3. Rays through CSG in closed form spans and single hits]] - `contains` [EXTRACTED]
- [[4. Occupancy structures on the GPU, and oriented surface primitives]] - `contains` [EXTRACTED]
- [[5. Geometry as code, relations between bodies, and differentiable function representation]] - `contains` [EXTRACTED]
- [[6. Calculus for CAD and CAM, contouring, baselines for measuring, and tool standards]] - `contains` [EXTRACTED]
- [[Citations corrected]] - `contains` [EXTRACTED]
- [[Credit, and what is fieldgeom's own]] - `contains` [EXTRACTED]
- [[Other systems named in the README's comparison]] - `contains` [EXTRACTED]
- [[REFERENCES_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_282