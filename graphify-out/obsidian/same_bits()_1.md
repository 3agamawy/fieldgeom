---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# same_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:122)

```cpp
bool same_bits(const fg::eval::Sample& a, const fg::eval::Sample& b) {
  return std::memcmp(&a.value, &b.value, sizeof a.value) == 0 &&
         std::memcmp(&a.error_bound, &b.error_bound, sizeof a.error_bound) == 0 &&
         std::memcmp(&a.gradient, &b.gradient, sizeof a.gradient) == 0 && a.patch == b.patch &&
         a.status == b.status;
}
```
<!-- context:end -->

## Connections
- [[Sample_10]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds