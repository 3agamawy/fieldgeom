---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# Truth

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:80)

```cpp
// What the reference knows about a point.
struct Truth {
  double value = 0.0;       // the smallest part distance
  double second = 0.0;      // the next smallest
  std::size_t nearest = 0;  // the placed part that gives the smallest
  // How far the nearest part's closest point is from every other part. Positive: that point is
  // on the surface of the assembly, so `value` is the true signed distance. Zero or negative: it
  // lies on or in another part, a contact.
  double margin = 0.0;
};
```
<!-- context:end -->

## Connections
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[margin]] - `defines` [EXTRACTED]
- [[nearest_2]] - `defines` [EXTRACTED]
- [[second]] - `defines` [EXTRACTED]
- [[size_t_2]] - `references` [EXTRACTED]
- [[truth()]] - `references` [EXTRACTED]
- [[value_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests