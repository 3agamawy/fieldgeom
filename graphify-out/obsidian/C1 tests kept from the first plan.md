---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L112"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# C1 tests kept from the first plan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **C1 (Phase 2), kept from the first plan**
>
> `C1.md` is the old M1 spec. Its non-sweep tests are the P2 rows above. What remains for C1:
>
> | Module | Tests |
> |---|---|
> | prim / profile | a quarter-circle-and-line profile revolved equals the sphere and cylinder it should; profile distance against a brute-force polyline |
> | sweep | ball sweep equals capsule; ball-end sweep against dense time sampling; error bound covers the difference |
> | query | the height search on shapes with known answers (sphere top, box top, two overlapping spheres) before it is used on the cusp |
> | end to end | the cusp test and its three side checks |
>
> The C2 criterion "results with culling are identical to results without" is a bit-for-bit
> comparison of value, gradient, patch id and status between the cached and uncached evaluators, on
> random scenes and on the 500,000-move workload. The suites are written so that they run against a
> second evaluator without change, which is also how P3 compares the GPU with the CPU.

Open in VS Code: [docs/specs/TEST_PLAN.md:112](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:112)
<!-- context:end -->

## Connections
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping