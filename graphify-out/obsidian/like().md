---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# like()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:141)

```cpp
// Mark 67. The same value within the two bounds, the same status, and the same side wherever
// both are certain of it.
bool like(const Sample& origin, const Sample& far, double rounding) {
  if (origin.status != far.status) return false;
  if (!(std::fabs(origin.value - far.value) <= origin.error_bound + far.error_bound + rounding)) {
    return false;
  }
  const bool sure = std::fabs(origin.value) > origin.error_bound + rounding &&
                    std::fabs(far.value) > far.error_bound + rounding;
  return !sure || (origin.value < 0.0) == (far.value < 0.0);
}
```
<!-- context:end -->

## Connections
- [[Sample_25]] - `references` [EXTRACTED]
- [[compare()_3]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67