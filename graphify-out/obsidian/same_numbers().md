---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# same_numbers()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:98](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:98)

```cpp
// Every number of the two answers, bit for bit, and the status.
bool same_numbers(const Sample& a, const Sample& b) {
  return same_bits(a.value, b.value) && same_bits(a.error_bound, b.error_bound) &&
         same_bits(a.gradient.x, b.gradient.x) && same_bits(a.gradient.y, b.gradient.y) &&
         same_bits(a.gradient.z, b.gradient.z) && a.status == b.status;
}
```
<!-- context:end -->

## Connections
- [[Sample_4]] - `references` [EXTRACTED]
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[same_bits()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105