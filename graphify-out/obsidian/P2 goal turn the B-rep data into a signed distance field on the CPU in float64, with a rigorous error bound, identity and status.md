---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L8"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# P2 goal: turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **1. Goal**
>
> Turn the B-rep data that P1 reads into a signed distance field on the CPU, in float64, with a
> rigorous error bound, the face and assembly instance behind every value, and an honest status. This
> is the reference that the GPU must later match.
>
> What you can do when P2 is done: load a STEP file from Python or C++, ask for the signed distance
> at any set of points, and get for each point the value, the error bound, the gradient, the face and
> instance it belongs to, and whether the value is certified.
>

Open in VS Code: [docs/specs/P2.md:8](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:8)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics