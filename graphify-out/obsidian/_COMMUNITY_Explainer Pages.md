---
type: community
members: 67
---

# Explainer Pages

**Members:** 67 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[interactivesindex.html|docs/interactives/index.html]]: 6
- [[interactivesREADME|docs/interactives/README.md]]: 5
- [[interactivesw02-plate-2d.html|docs/interactives/w02-plate-2d.html]]: 4
- [[interactivesw05-plate-3d.html|docs/interactives/w05-plate-3d.html]]: 4
- [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]]: 4
- [[interactivesw07-brep-pipeline.html|docs/interactives/w07-brep-pipeline.html]]: 4
- [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]]: 4
- [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]]: 4
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 3
- [[shim.js|docs/interactives/shim.js]]: 3
- [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]]: 3
- [[interactivesw10-two-chip-race.html|docs/interactives/w10-two-chip-race.html]]: 3
- [[README|README.md]]: 2
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[interactivesw01-stack.html|docs/interactives/w01-stack.html]]: 2
- [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]]: 2
- [[interactivesw04-bvh.html|docs/interactives/w04-bvh.html]]: 2
- [[imgbrep-pipeline.png|docs/interactives/img/brep-pipeline.png]]: 1
- [[imgbrep-vs-field.png|docs/interactives/img/brep-vs-field.png]]: 1
- [[imgbvh.png|docs/interactives/img/bvh.png]]: 1
- [[imgcpu-gpu.png|docs/interactives/img/cpu-gpu.png]]: 1
- [[imgface-set.png|docs/interactives/img/face-set.png]]: 1
- [[imgplate-2d.png|docs/interactives/img/plate-2d.png]]: 1
- [[imgplate-3d.png|docs/interactives/img/plate-3d.png]]: 1
- [[imgtwo-chip-race.png|docs/interactives/img/two-chip-race.png]]: 1
- [[imgwhole-stack.png|docs/interactives/img/whole-stack.png]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
<!-- context:end -->

## Members
- [[A 3D probe sphere of radius d touches the part exactly at the closest point]] - concept - docs/interactives/w05-plate-3d.html
- [[An edit passes three converters on the translated side and none on the field side]] - rationale - docs/interactives/w11-whole-stack.html
- [[B-rep in 3D 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through]] - concept - docs/interactives/w05-plate-3d.html
- [[B-rep kernel column (Open CASCADE, Parasolid) editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render]] - concept - docs/interactives/w01-stack.html
- [[Each hole cuts the result of the one before, so B-rep Booleans run one after another]] - rationale - docs/interactives/w07-brep-pipeline.html
- [[Each page sits in an iframe whose height follows a message (fgH) posted through shim.js]] - concept - docs/interactives/index.html
- [[Eleven explainer pages, one line each on what it shows]] - concept - docs/interactives/README.md
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - concept - docs/interactives/w04-bvh.html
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
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies]] - rationale - docs/interactives/w07-brep-pipeline.html
- [[Never state a number you did not measure; say what could not be verified]] - rationale - docs/PROJECT_BRIEF.md
- [[Node kinds primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep]] - concept - docs/ARCHITECTURE.md
- [[One kernel serves CAD, CAM, CNC and CMM through the same field graph]] - rationale - docs/PROJECT_BRIEF.md
- [[Part one B-rep versus field (w01 to w05)]] - concept - docs/interactives/index.html
- [[Part three fields through the whole stack (w11)]] - concept - docs/interactives/index.html
- [[Part two CPU versus GPU (w06 to w10)]] - concept - docs/interactives/index.html
- [[Race any two of five chips on the same field, with precision, resolution and face count]] - concept - docs/interactives/w10-two-chip-race.html
- [[Rule 5 a number in a document comes from a test or benchmark that was run]] - rationale - docs/specs/TEST_PLAN.md
- [[Served by GitHub Pages from docs on main (docs.nojekyll)]] - concept - docs/interactives/README.md
- [[The API is batch-first arrays in, arrays out]] - rationale - docs/ARCHITECTURE.md
- [[The B-rep side changes topology as the hole moves a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge]] - concept - docs/interactives/w02-plate-2d.html
- [[The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number]] - concept - docs/interactives/w02-plate-2d.html
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - concept - docs/interactives/w03-face-set.html
- [[The pages are modelled illustrations, not measurements]] - rationale - docs/interactives/README.md
- [[The pictures in img are what the top README shows, taken from the pages in a headless browser]] - concept - docs/interactives/README.md
- [[Three timelines for drilling holes, tessellating and drawing all on CPU, the usual split, and the kernel pushed onto the GPU]] - concept - docs/interactives/w07-brep-pipeline.html
- [[Too little work leaves most warp slots of a big chip idle]] - concept - docs/interactives/w10-two-chip-race.html
- [[Translated stack design B-rep, display triangles, CAM mesh, inspection mesh; three conversions, ids lost, errors add up]] - concept - docs/interactives/w11-whole-stack.html
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - concept - README.md
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - concept - README.md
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
- [[post()]] - code - docs/interactives/shim.js
- [[ramp()]] - code - docs/interactives/shim.js
- [[shim.js]] - code - docs/interactives/shim.js

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Explainer_Pages
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 6 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 5 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 2 edges to [[_COMMUNITY_Reading List Papers]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Reference Rules and Papers]]

## Top bridge nodes
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - degree 7, connects to 3 communities
- [[interactivesw03-face-set.html]] - degree 8, connects to 2 communities
- [[interactivesw09-gpu-generations.html]] - degree 7, connects to 2 communities
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - degree 6, connects to 2 communities
- [[The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number]] - degree 5, connects to 2 communities