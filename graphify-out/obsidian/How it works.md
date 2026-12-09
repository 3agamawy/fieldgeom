---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 333"
location: "L42"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_333
---

# How it works

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FORMULA_10|docs/reports/FORMULA.md]] › The formula of a design on the GPU
> **How it works**
>
> - The design becomes a list of simple shapes. The GPU works out all of them at each point, in
>   float32 with a bound on every rounding. Processor and GPU give the same bits.
> - **Shapes drawn in pieces become one.** A pocket is often drawn as boxes, cylinders and rings that
>   overlap, and the faces between them are not there. The formula recognises plates with rounded
>   corners, slots, and round or ball-nosed floors. `rounded_pocket` goes from 21 shapes to 2. Without
>   this, 8% of the tool places on that part were unsure.
> - **A cut that ends outside the part has no end.** That end would only be in the way.
> - **Rims and chamfer edges** get one more look, from the place where the missing face would be.
>

Open in VS Code: [docs/reports/FORMULA.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md:42)
<!-- context:end -->

## Connections
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_333