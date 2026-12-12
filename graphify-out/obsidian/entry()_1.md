---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# entry()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:56)

```cpp
// The entry of the feature of this kind whose axis passes (x, y) as imported.
RoundEntry entry(const Document& doc, RoundKind kind, double x, double y, double radius) {
  for (const RoundEntry& e : doc.round_features()) {
    if (e.feature.kind == kind && std::abs(e.feature.from.x - x) < 1e-9 &&
        std::abs(e.feature.from.y - y) < 1e-9 && std::abs(e.feature.radius - radius) < 1e-9) {
      return e;
    }
  }
  ADD_FAILURE() << "no such feature at " << x << ", " << y;
  return {};
}
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[RoundEntry_2]] - `references` [EXTRACTED]
- [[RoundKind]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173