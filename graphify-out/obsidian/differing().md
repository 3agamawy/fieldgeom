---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# differing()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:85)

```cpp
int differing(const std::vector<eval::Sample>& a, const std::vector<eval::Sample>& b) {
  int n = 0;
  for (std::size_t i = 0; i < a.size(); ++i) n += same_bits(a[i], b[i]) ? 0 : 1;
  return n;
}
```
<!-- context:end -->

## Connections
- [[Sample_29]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[same_bits()_3]] - `calls` [EXTRACTED]
- [[vector_93]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271