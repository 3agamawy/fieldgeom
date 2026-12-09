---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# tool()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:48)

```cpp
// A 6 mm ball-nosed tool, 45 mm out of a 24 mm holder.
std::vector<brick::Ball> tool() {
  std::vector<brick::Ball> body;
  for (int i = 0; i < 24; ++i) {
    body.push_back({0.0F, 0.0F, 3.0F + 1.8F * static_cast<float>(i), 3.0F});
  }
  for (int i = 0; i < 8; ++i) {
    body.push_back({0.0F, 0.0F, 57.0F + 7.5F * static_cast<float>(i), 12.0F});
  }
  return body;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[check()_4]] - `calls` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[vector_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69