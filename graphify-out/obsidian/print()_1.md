---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 364"
location: "L188"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_364
---

# print()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:188](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:188)

```cpp
void print(const std::string& name, const Surface& s) {
  std::cout << "[ surface  ] " << name << ": " << s.triangles.size() / 3 << " triangles, "
            << s.points.size() << " corners, tolerance " << s.tolerance << " mm, " << s.probed
            << " points probed, farthest " << s.farthest << " mm, smallest cell " << s.smallest_cell
            << " mm, suspect " << s.suspect << "\n";
}
```
<!-- context:end -->

## Connections
- [[Surface_25]] - `references` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_364