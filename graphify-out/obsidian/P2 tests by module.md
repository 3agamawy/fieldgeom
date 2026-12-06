---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L67"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# P2 tests by module

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **P2, by module**
>
> Pass criteria: `P2.md` section 8.
>
> | Module | Tests |
> |---|---|
> | core / `Interval` | enclosure of each operation by error-free transformations (two-sum, two-product); monotonicity; behaviour at zero and at infinities; floating-point environment check |
> | prim | per primitive: hand-computed values, sign on each side, gradient against central differences, closest point, face numbers, range encloses, range narrows as the box shrinks. Cone: the apex region against brute force |
> | graph | class of every node kind against the table in the architecture; random trees; validation rejects the invalid offset and the incomplete input; parameter edit changes only what depends on it |
> | compile | the tape evaluates to the same value as a direct recursive evaluation of the graph, bit for bit; tie-break by lower index |
> | eval | status follows the class and the witness check; batch evaluation equals one-at-a-time evaluation bit for bit; thread count does not change results |
> | brep / edges | closest point on segment, arc and elliptical arc against dense sampling, including ends and the special positions |
> | brep / foot points | each surface against a numerical minimization from many starts; special positions |
> | brep / in-trim | against the slow winding-number method; paths through vertices and along edges; undecided band width |
> | brep / distance and sign | the references of `P2.md` section 4 on every model |
> | brep / hierarchy | identical to exhaustive search, bit for bit |
> | brep / bound-only | the B-spline-face bracket |
> | assemblies | plate and bolts: values, statuses at contacts, occurrence ids |
> | bindings | Python against C++, bit for bit |
>

Open in VS Code: [docs/specs/TEST_PLAN.md:67](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:67)
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping