---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# same_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:58)

```cpp
bool same_bits(const eval::Sample& a, const eval::Sample& b) {
  return std::memcmp(&a.value, &b.value, 8) == 0 &&
         std::memcmp(&a.error_bound, &b.error_bound, 8) == 0 &&
         std::memcmp(&a.gradient, &b.gradient, sizeof(Vec3)) == 0 && a.patch == b.patch &&
         a.status == b.status;
}
```
<!-- context:end -->

## Connections
- [[Sample_13]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170