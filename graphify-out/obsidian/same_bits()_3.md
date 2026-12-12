---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# same_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:48)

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
- [[Sample_29]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[differing()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271