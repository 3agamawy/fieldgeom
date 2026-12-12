---
source_file: "tests/sweep_test.cpp"
type: "code"
community: "Community 335"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_335
---

# bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep_test.cpp]] · [tests/sweep_test.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:25)

```cpp
std::uint64_t bits(double x) {
  std::uint64_t b = 0;
  std::memcpy(&b, &x, 8);
  return b;
}
```
<!-- context:end -->

## Connections
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[sweep_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_335