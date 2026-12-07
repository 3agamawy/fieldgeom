---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:165](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:165)

```cpp
std::string at(const Case& c, Vec3 p) {
  char text[200];
  std::snprintf(text, sizeof text, " %s at (%.17g, %.17g, %.17g)", c.name.c_str(), p.x, p.y, p.z);
  return text;
}
```
<!-- context:end -->

## Connections
- [[Case_1]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34