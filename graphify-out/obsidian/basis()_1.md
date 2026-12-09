---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# basis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:53)

```cpp
// The basis function number i of degree p, by its definition.
double basis(const std::vector<double>& k, std::size_t i, std::uint32_t p, double t, double last) {
  if (p == 0) {
    return (k[i] <= t && t < k[i + 1]) || (t == last && k[i] < t && t == k[i + 1]) ? 1.0 : 0.0;
  }
  double out = 0.0;
  if (k[i + p] > k[i]) {
    out += (t - k[i]) / (k[i + p] - k[i]) * basis(k, i, p - 1, t, last);
  }
  if (k[i + p + 1] > k[i + 1]) {
    out += (k[i + p + 1] - t) / (k[i + p + 1] - k[i + 1]) * basis(k, i + 1, p - 1, t, last);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[basis()_1]] - `calls` [EXTRACTED]
- [[by_definition()_1]] - `calls` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_44]] - `references` [EXTRACTED]
- [[uint32_t_67]] - `references` [EXTRACTED]
- [[vector_86]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354