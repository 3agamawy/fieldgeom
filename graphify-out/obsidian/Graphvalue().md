---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L318"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Graph::value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::value` · in [[graph.cpp]] · [src/graph/graph.cpp:318](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:318)

```cpp
double Graph::value(const Scalar& s) const {
  if (const double* literal = std::get_if<double>(&s)) {
    return *literal;
  }
  const Param* p = find_param(std::get<ParamId>(s));
  return p != nullptr ? p->value : std::numeric_limits<double>::quiet_NaN();
}
```
<!-- context:end -->

## Connections
- [[dot-find_param()]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission