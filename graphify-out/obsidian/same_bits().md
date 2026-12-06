---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# same_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:219](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:219)

```cpp
bool same_bits(const fg::eval::Sample& a, const fg::eval::Sample& b) {
  return bits(a.value) == bits(b.value) && bits(a.error_bound) == bits(b.error_bound) &&
         bits(a.gradient.x) == bits(b.gradient.x) && bits(a.gradient.y) == bits(b.gradient.y) &&
         bits(a.gradient.z) == bits(b.gradient.z) && a.patch == b.patch && a.status == b.status;
}
```
<!-- context:end -->

## Connections
- [[Sample_8]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[bits()]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission