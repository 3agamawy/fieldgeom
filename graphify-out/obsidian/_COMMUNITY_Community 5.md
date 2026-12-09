---
type: community
members: 71
---

# Community 5

**Members:** 71 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A 3D probe sphere of radius d touches the part exactly at the closest point]] - concept - docs/interactives/w05-plate-3d.html
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[B-rep in 3D 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through]] - concept - docs/interactives/w05-plate-3d.html
- [[B-rep kernel column (Open CASCADE, Parasolid) editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render]] - concept - docs/interactives/w01-stack.html
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[Each hole cuts the result of the one before, so B-rep Booleans run one after another]] - rationale - docs/interactives/w07-brep-pipeline.html
- [[Each page sits in an iframe whose height follows a message (fgH) posted through shim.js]] - concept - docs/interactives/index.html
- [[Eleven explainer pages, one line each on what it shows]] - concept - docs/interactives/README.md
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Field graph nodes primitives, transforms, Booleans, offsets, revolved profile, imported B-rep face sets]] - concept - docs/PROJECT_BRIEF.md
- [[Field in 3D see-through shells at d = 0.12, 0.24 and 0.36, ray-marched in WebGL]] - concept - docs/interactives/w05-plate-3d.html
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - concept - docs/interactives/w11-whole-stack.html
- [[Five devices compared i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency]] - concept - docs/interactives/w09-gpu-generations.html
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Four jobs raced, B-rep kernel on CPU against field on GPU build the part, edit every hole, measure 1M scan points, redraw one frame]] - concept - docs/interactives/w08-brep-vs-field.html
- [[GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them]] - rationale - docs/interactives/index.html
- [[GPU launch and copy overhead decides small jobs]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[Hover probe the distance, which leaf decided it, and a circle of that radius that holds no surface]] - concept - docs/interactives/w02-plate-2d.html
- [[In a field a Boolean is one more max() and an edit changes one number; there is no topology to rebuild]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies]] - rationale - docs/interactives/w07-brep-pipeline.html
- [[Node kinds primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep]] - concept - docs/ARCHITECTURE.md
- [[One kernel serves CAD, CAM, CNC and CMM through the same field graph]] - rationale - docs/PROJECT_BRIEF.md
- [[Part one B-rep versus field (w01 to w05)]] - concept - docs/interactives/index.html
- [[Part three fields through the whole stack (w11)]] - concept - docs/interactives/index.html
- [[Part two CPU versus GPU (w06 to w10)]] - concept - docs/interactives/index.html
- [[Race any two of five chips on the same field, with precision, resolution and face count]] - concept - docs/interactives/w10-two-chip-race.html
- [[Served by GitHub Pages from docs on main (docs.nojekyll)]] - concept - docs/interactives/README.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[The API is batch-first arrays in, arrays out]] - rationale - docs/ARCHITECTURE.md
- [[The B-rep side changes topology as the hole moves a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge]] - concept - docs/interactives/w02-plate-2d.html
- [[The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number]] - concept - docs/interactives/w02-plate-2d.html
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - concept - docs/interactives/w03-face-set.html
- [[The pictures in img are what the top README shows, taken from the pages in a headless browser]] - concept - docs/interactives/README.md
- [[Three timelines for drilling holes, tessellating and drawing all on CPU, the usual split, and the kernel pushed onto the GPU]] - concept - docs/interactives/w07-brep-pipeline.html
- [[Too little work leaves most warp slots of a big chip idle]] - concept - docs/interactives/w10-two-chip-race.html
- [[Translated stack design B-rep, display triangles, CAM mesh, inspection mesh; three conversions, ids lost, errors add up]] - concept - docs/interactives/w11-whole-stack.html
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - concept - README.md
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - concept - README.md
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - concept - docs/COST_PLAN.md
- [[imgbrep-pipeline.png]] - image - docs/interactives/img/brep-pipeline.png
- [[imgbrep-vs-field.png]] - image - docs/interactives/img/brep-vs-field.png
- [[imgbvh.png]] - image - docs/interactives/img/bvh.png
- [[imgcpu-gpu.png]] - image - docs/interactives/img/cpu-gpu.png
- [[imgface-set.png]] - image - docs/interactives/img/face-set.png
- [[imgplate-2d.png]] - image - docs/interactives/img/plate-2d.png
- [[imgplate-3d.png]] - image - docs/interactives/img/plate-3d.png
- [[imgtwo-chip-race.png]] - image - docs/interactives/img/two-chip-race.png
- [[imgwhole-stack.png]] - image - docs/interactives/img/whole-stack.png
- [[interactivesREADME]] - document - docs/interactives/README.md
- [[interactivesindex.html]] - document - docs/interactives/index.html
- [[interactivesw01-stack.html]] - document - docs/interactives/w01-stack.html
- [[interactivesw02-plate-2d.html]] - document - docs/interactives/w02-plate-2d.html
- [[interactivesw03-face-set.html]] - document - docs/interactives/w03-face-set.html
- [[interactivesw04-bvh.html]] - document - docs/interactives/w04-bvh.html
- [[interactivesw05-plate-3d.html]] - document - docs/interactives/w05-plate-3d.html
- [[interactivesw06-cpu-gpu-fields.html]] - document - docs/interactives/w06-cpu-gpu-fields.html
- [[interactivesw07-brep-pipeline.html]] - document - docs/interactives/w07-brep-pipeline.html
- [[interactivesw08-brep-vs-field.html]] - document - docs/interactives/w08-brep-vs-field.html
- [[interactivesw09-gpu-generations.html]] - document - docs/interactives/w09-gpu-generations.html
- [[interactivesw10-two-chip-race.html]] - document - docs/interactives/w10-two-chip-race.html
- [[interactivesw11-whole-stack.html]] - document - docs/interactives/w11-whole-stack.html
- [[post()_1]] - code - docs/interactives/shim.js
- [[ramp()]] - code - docs/interactives/shim.js
- [[shim.js]] - code - docs/interactives/shim.js

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_5
SORT file.name ASC
```

## Connections to other communities
- 11 edges to [[_COMMUNITY_Community 33]]
- 10 edges to [[_COMMUNITY_Community 3]]
- 8 edges to [[_COMMUNITY_Community 204]]
- 6 edges to [[_COMMUNITY_Community 2]]
- 4 edges to [[_COMMUNITY_Community 9]]
- 3 edges to [[_COMMUNITY_Community 36]]
- 3 edges to [[_COMMUNITY_Community 47]]
- 2 edges to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 78]]

## Top bridge nodes
- [[Step 4 GPU speed check at equal error bound]] - degree 7, connects to 3 communities
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - degree 7, connects to 3 communities
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - degree 4, connects to 3 communities
- [[interactivesw03-face-set.html]] - degree 8, connects to 2 communities
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - degree 6, connects to 2 communities