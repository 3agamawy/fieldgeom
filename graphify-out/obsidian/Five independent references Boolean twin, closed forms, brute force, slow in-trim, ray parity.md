---
source_file: "docs/specs/P2.md"
type: "rationale"
community: "Test Plan Rules"
location: "L83"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Test_Plan_Rules
---

# Five independent references: Boolean twin, closed forms, brute force, slow in-trim, ray parity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A test never compares the code with itself

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **4. References the tests compare against**
>
> A test never compares the code with itself. Five independent references are used.
>
> | Reference | What it gives | Independent because |
> |---|---|---|
> | The Boolean twin: each test model is also a min/max expression of primitives | the **sign** everywhere, exactly. The **distance** wherever the expression's own witness check certifies it | it shares no code with the B-rep path, only the primitives, which have their own tests |
> | Closed forms | the distance for the single-primitive models (box, cylinder, sphere, torus) | formulas checked by hand |
> | Brute force: dense samples of every face and edge | an upper bound on the distance, within the sample spacing of the truth, and the nearest face | the samples are placed and filtered by separate test code, using the slow method below |
> | Slow in-trim: winding number in the surface's parameter domain from finely sampled boundary curves | whether a surface point is inside a face | a different method from the production test |
> | Ray parity | the sign | it does not use face normals at all, so it also catches a wrong normal convention in the reader, which the normal-based rule alone would not |
>

Open in VS Code: [docs/specs/P2.md:83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:83)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]], [[P2 criteria 8 and 9 distance against closed forms and against brute force]], [[P2 criterion 11 the in-trim test against the slow method]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `references` [INFERRED]
- [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]] - `references` [EXTRACTED]
- [[Rule 3 references are independent, never the same code path]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Test_Plan_Rules