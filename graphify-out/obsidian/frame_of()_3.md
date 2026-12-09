---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# frame_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:34)

```cpp
Frame3 frame_of(const Graph& g, const Node& n) {
  std::array<double, 12> v{0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
  for (std::size_t i = 0; i < std::min(n.args.size(), v.size()); ++i) v[i] = g.value(n.args[i]);
  return {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
}
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224