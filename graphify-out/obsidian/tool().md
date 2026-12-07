---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 184"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# tool()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:237](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:237)

```cpp
// A tool with a holder: a ball-nosed tip, a shank and a thick part above it.
std::vector<brick::Ball> tool(float size) {
  std::vector<brick::Ball> out;
  for (int i = 0; i < 8; ++i) {
    out.push_back({0.0F, 0.0F, 0.05F * size * (1.0F + static_cast<float>(i)), 0.05F * size});
  }
  for (int i = 0; i < 4; ++i) {
    out.push_back({0.02F * size * static_cast<float>(i), 0.0F, 0.6F * size, 0.12F * size});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184