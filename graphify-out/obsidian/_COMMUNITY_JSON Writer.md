---
type: community
members: 56
---

# JSON Writer

**Members:** 56 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[A2 which CAD systems and STEP exporters do the customers use]] - concept - docs/OPEN_QUESTIONS.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - concept - docs/OPEN_QUESTIONS.md
- [[C5 matching faces between two exports of the same part]] - concept - docs/OPEN_QUESTIONS.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[D3 the review of libfive and nTop is still owed before M7]] - concept - docs/OPEN_QUESTIONS.md
- [[Decisions made by the user (U1 to U17)]] - concept - docs/DECISIONS.md
- [[Deliberately left open (section 16)]] - concept - docs/ARCHITECTURE.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - rationale - docs/PROJECT_BRIEF.md
- [[Equal accuracy needs a definition before the voxel baseline is built]] - concept - docs/refs/READING_LIST.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - concept - docs/interactives/w04-bvh.html
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - concept - docs/PROJECT_BRIEF.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - paper - docs/refs/READING_LIST.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[Not given yet a stable face name across re-imports, and names for the pieces of a split face]] - concept - docs/ARCHITECTURE.md
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - concept - docs/DECISIONS.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - paper - docs/refs/READING_LIST.md
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - concept - docs/ARCHITECTURE.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U11 the three thesis-check definitions are settled before gate G1]] - rationale - docs/DECISIONS.md
- [[U12 naming of faces that an edit splits or merges is done in M7]] - rationale - docs/DECISIONS.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - concept - README.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[docsOPEN_QUESTIONS]] - document - docs/OPEN_QUESTIONS.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[imgbvh.png]] - image - docs/interactives/img/bvh.png
- [[interactivesw04-bvh.html]] - document - docs/interactives/w04-bvh.html
- [[libfive and nTop no certified distance bound and no persistent identity found (weak evidence)]] - concept - docs/refs/READING_LIST.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/JSON_Writer
SORT file.name ASC
```

## Connections to other communities
- 36 edges to [[_COMMUNITY_Community 0]]
- 20 edges to [[_COMMUNITY_Community 8]]
- 16 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 14 edges to [[_COMMUNITY_Explainer Pages]]
- 10 edges to [[_COMMUNITY_Community 6]]
- 8 edges to [[_COMMUNITY_Geometry Reader]]
- 7 edges to [[_COMMUNITY_Community 16]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 3 edges to [[_COMMUNITY_Community 153]]
- 3 edges to [[_COMMUNITY_Community 64]]
- 3 edges to [[_COMMUNITY_Community 96]]
- 2 edges to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 95]]

## Top bridge nodes
- [[docsOPEN_QUESTIONS]] - degree 19, connects to 9 communities
- [[docsENVIRONMENT]] - degree 14, connects to 7 communities
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 6 communities
- [[P3 GPU evaluation]] - degree 18, connects to 5 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 5 communities