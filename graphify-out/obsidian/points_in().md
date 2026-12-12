---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 276"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_276
---

# points_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames_test.cpp]] · [tests/frames_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:55)

```cpp
std::vector<Placed> points_in(FrameId frame, int n) {
  Numbers rng(0x5eed0159);
  std::vector<Placed> out;
  for (int i = 0; i < n; ++i) {
    out.push_back({frame, rng.in({-5, -5, 20}, {45, 45, 48})});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Placed_6]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[frames_test.cpp]] - `contains` [EXTRACTED]
- [[vector_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_276