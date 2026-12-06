---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 158"
location: "L9"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:9](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:9)

```cpp
eval::Sample probe(const compile::Program& program, const Vec3& p,
                   const eval::EvalOptions& options) {
  return eval::evaluate(program, p, options).sample;
}
```
<!-- context:end -->

## Connections
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Sample_5]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]
- [[slice()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158