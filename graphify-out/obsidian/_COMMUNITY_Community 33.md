---
type: community
members: 77
---

# Community 33

**Members:** 77 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - paper - docs/refs/READING_LIST.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - paper - docs/refs/READING_LIST.md
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - rationale - docs/DECISIONS.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - rationale - docs/DECISIONS.md
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - rationale - docs/DECISIONS.md
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - concept - docs/specs/P2.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Subdivision a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow]] - concept - docs/ARCHITECTURE.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_33
SORT file.name ASC
```

## Connections to other communities
- 30 edges to [[_COMMUNITY_Community 5]]
- 23 edges to [[_COMMUNITY_Community 10]]
- 21 edges to [[_COMMUNITY_Community 2]]
- 18 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 14 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 12 edges to [[_COMMUNITY_Explainer Pages]]
- 11 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Web Stack Licences]]
- 6 edges to [[_COMMUNITY_Community 51]]
- 5 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Community 94]]
- 2 edges to [[_COMMUNITY_Community 124]]
- 2 edges to [[_COMMUNITY_Community 7]]
- 2 edges to [[_COMMUNITY_Community 79]]
- 1 edge to [[_COMMUNITY_Community 28]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 127]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Job Context]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 7 communities
- [[specsP2]] - degree 16, connects to 6 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 5 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 5 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 4 communities