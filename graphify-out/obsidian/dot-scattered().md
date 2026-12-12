---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 246"
location: "L822"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# .scattered()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:822](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:822)

```cpp
  static std::vector<Vec3> scattered(const fg::Box3& box, int count, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<double> u(-0.1, 1.1);
    const Vec3 size = box.hi - box.lo;
    std::vector<Vec3> out;
    for (int i = 0; i < count; ++i) {
      out.push_back(box.lo + Vec3{u(rng) * size.x, u(rng) * size.y, u(rng) * size.z});
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint64_t_57]] - `references` [EXTRACTED]
- [[vector_123]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246