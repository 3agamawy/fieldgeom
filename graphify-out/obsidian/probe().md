---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 119"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:10](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:10)

```cpp
eval::Sample probe(const compile::Program& program, const Vec3& p,
                   const eval::EvalOptions& options) {
  return eval::evaluate(program, p, options).sample;
}
```
<!-- context:end -->

## Connections
- [[As built in step 2 probe, closest_point, slice_points and slice, all taking the compiled program]] - `implements` [INFERRED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[F10 queries take the compiled program, not a scene object]] - `rationale_for` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Sample_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]
- [[slice()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_119