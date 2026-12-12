---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:48)

```cpp
double draw(std::mt19937_64& rng, double lo, double hi) {
  return lo + (hi - lo) * static_cast<double>(rng() >> 11) * 0x1p-53;
}
```
<!-- context:end -->

## Connections
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[TEST_P()_2]] - `calls` [EXTRACTED]
- [[expect_body()]] - `calls` [EXTRACTED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[rewrite()]] - `calls` [EXTRACTED]
- [[sheet()]] - `calls` [EXTRACTED]
- [[some_knots()]] - `calls` [EXTRACTED]
- [[wavy_block()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354