---
type: community
members: 91
---

# Community 24

**Members:** 91 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - concept - CMakeLists.txt
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - concept - docs/specs/C1.md
- [[CLAUDE]] - document - CLAUDE.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - concept - docs/specs/M0.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - concept - docs/ARCHITECTURE.md
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - rationale - docs/DECISIONS.md
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Node.js and npm are not installed; needed for P4]] - concept - docs/ENVIRONMENT.md
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - concept - docs/specs/P1.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[One interface for every leaf leaf_eval and leaf_range]] - rationale - docs/ARCHITECTURE.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Q1.4 Assemblies parts placed by transforms, then by mates]] - concept - docs/PRODUCT_ROADMAP.md
- [[README]] - document - README.md
- [[Repository layout]] - concept - README.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention warning several papers use positive inside]] - concept - docs/refs/READING_LIST.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - concept - docs/ARCHITECTURE.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[build.ps1]] - code - tools/build.ps1
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[fieldgeom a GPU-native, field-based geometry engine, and in the long run a CADCAM product]] - concept - README.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[specsP1]] - document - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_24
SORT file.name ASC
```

## Connections to other communities
- 29 edges to [[_COMMUNITY_Community 2]]
- 25 edges to [[_COMMUNITY_Community 26]]
- 23 edges to [[_COMMUNITY_Community 96]]
- 18 edges to [[_COMMUNITY_Community 3]]
- 17 edges to [[_COMMUNITY_Community 16]]
- 15 edges to [[_COMMUNITY_Community 5]]
- 14 edges to [[_COMMUNITY_Community 47]]
- 11 edges to [[_COMMUNITY_Community 36]]
- 6 edges to [[_COMMUNITY_Community 43]]
- 5 edges to [[_COMMUNITY_Community 128]]
- 3 edges to [[_COMMUNITY_Community 133]]
- 3 edges to [[_COMMUNITY_Community 152]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 2 edges to [[_COMMUNITY_Community 117]]
- 2 edges to [[_COMMUNITY_Community 7]]
- 2 edges to [[_COMMUNITY_Community 137]]
- 2 edges to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 214]]
- 1 edge to [[_COMMUNITY_Community 38]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 62]]
- 1 edge to [[_COMMUNITY_Community 6]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 13 communities
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 6 communities
- [[specsP1]] - degree 13, connects to 6 communities
- [[docsARCHITECTURE]] - degree 20, connects to 5 communities