---
source_file: "README.md"
type: "concept"
community: "Explainer Pages"
location: "L17"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Why fields, and why on the GPU: seven interactives (modelled, not measured)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Why fields, and why on the GPU**
>
> Seven interactives explain the idea. Click a picture to open the live version. They show the
> planned design with simple shapes, not fieldgeom's code, and every timing in them is modelled from
> published peak specifications, not measured. Step 4 of the plan below is the speed check that will
> measure them.
>
> **1. B-rep against field, in 2D**
>
> [[imgplate-2d.png|![A plate with a hole as a B-rep and as a distance field, in 2D]]](https://3agamawy.github.io/fieldgeom/interactives/#plate-2d)
>
> A B-rep kernel such as Parasolid or Open CASCADE holds the plate as a graph of faces, edges and
> vertices. Slide the hole across the plate's edge and that graph has to be cut and sewn again. As a
> field the same plate is one function, `max(box, -hole)`, and moving the hole changes one number.
>
> **2. The same plate in 3D**
>
> [[imgplate-3d.png|![The plate in 3D: faces and edges on the left, shells of the field on the right]]](https://3agamawy.github.io/fieldgeom/interactives/#plate-3d)
>
> The field fills all of space. Each shell is the set of points at one distance from the part, and
> the probe sphere touches the part exactly at its closest point.
>
> **3. CPU against GPU**
>
> [[imgcpu-gpu.png|![A 6-core CPU and a GTX 1080 rendering the same field]]](https://3agamawy.github.io/fieldgeom/interactives/#cpu-gpu)
>
> An i7-8700K and a GTX 1080 render the same field. Large jobs in single precision belong on the
> GPU. Small jobs and double precision favour the CPU. Modelled, not measured.
>
> **4. GPU against a more powerful GPU**
>
> [[imgtwo-chip-race.png|![A GTX 1080 and an RTX 5090 rendering the same field]]](https://3agamawy.github.io/fieldgeom/interactives/#two-chips)
>
> The same race between any two chips, from the GTX 1080 of 2016 to an RTX 5090 and an H200. A
> bigger GPU needs a bigger batch of points before its advantage shows. Modelled, not measured.
> [All five chips on one chart](https://3agamawy.github.io/fieldgeom/interactives/#generations).
>
> **5. Why a GPU cannot shorten B-rep Booleans**
>
> [[imgbrep-pipeline.png|![Drilling holes into a plate with a B-rep kernel, timed three ways]]](https://3agamawy.github.io/fieldgeom/interactives/#brep-race)
>
> A B-rep kernel drills the holes one after another. Each hole cuts the result of the one before, so
> the Booleans form a chain that cannot be spread over many processors. Tessellating and drawing can
> be, which is why the usual split keeps the kernel on the CPU and gives the GPU only the triangles.
> Pushing the kernel itself onto the GPU does not help in this model: every hole still waits for the
> one before, and each small step pays for launching GPU work and copying its data across.
> Illustrative model, not measured.
>
> **6. How a field avoids that chain**
>
> [[imgbrep-vs-field.png|![A B-rep kernel on the CPU and a field on the GPU doing the same job on a plate with holes]]](https://3agamawy.github.io/fieldgeom/interactives/#head-to-head)
>
> In a field each hole is one more `max()`, and there is no topology to rebuild. The interactive runs
> four jobs both ways. In its model, building or editing the plate is about even at twelve holes and
> tips towards the field as holes are added. Measuring a million scan points is far faster as a
> field on the GPU. Redrawing an unchanged part is faster from the B-rep's cached triangles, which
> is the case fieldgeom's brick cache and meshing are planned for. Illustrative model, not measured.
>
> **7. Why fields through the whole stack**
>
>
> *… 11 more lines in the source.*

Open in VS Code: [README.md:17](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:17)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[The pictures in img are what the top README shows, taken from the pages in a headless browser]] - `references` [EXTRACTED]
- [[imgbrep-pipeline.png]] - `references` [EXTRACTED]
- [[imgbrep-vs-field.png]] - `references` [EXTRACTED]
- [[imgcpu-gpu.png]] - `references` [EXTRACTED]
- [[imgplate-2d.png]] - `references` [EXTRACTED]
- [[imgplate-3d.png]] - `references` [EXTRACTED]
- [[imgtwo-chip-race.png]] - `references` [EXTRACTED]
- [[imgwhole-stack.png]] - `references` [EXTRACTED]
- [[interactivesindex.html]] - `references` [EXTRACTED]
- [[interactivesw02-plate-2d.html]] - `references` [EXTRACTED]
- [[interactivesw05-plate-3d.html]] - `references` [EXTRACTED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]
- [[interactivesw10-two-chip-race.html]] - `references` [EXTRACTED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages