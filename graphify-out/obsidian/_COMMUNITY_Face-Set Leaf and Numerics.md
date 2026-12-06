---
type: community
members: 46
---

# Face-Set Leaf and Numerics

**Members:** 46 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 19
- [[docsDECISIONS|docs/DECISIONS.md]]: 10
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 7
- [[specsP2|docs/specs/P2.md]]: 5
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]]: 1
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - concept - docs/ARCHITECTURE.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - concept - docs/ARCHITECTURE.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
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
- [[One interface for every leaf leaf_eval and leaf_range]] - rationale - docs/ARCHITECTURE.md
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[Subdivision a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow]] - concept - docs/ARCHITECTURE.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - concept - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - concept - docs/ARCHITECTURE.md
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - concept - docs/ARCHITECTURE.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Face-Set_Leaf_and_Numerics
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Reading List Papers]]
- 19 edges to [[_COMMUNITY_Community 10]]
- 19 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 11 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 9 edges to [[_COMMUNITY_Community 51]]
- 8 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Explainer Pages]]
- 5 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 4 edges to [[_COMMUNITY_Community 18]]
- 4 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Community 121]]
- 1 edge to [[_COMMUNITY_Model Check Results]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 141]]
- 1 edge to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Community 30]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 7 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 6 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 5 communities
- [[specsP2]] - degree 16, connects to 5 communities
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - degree 10, connects to 5 communities