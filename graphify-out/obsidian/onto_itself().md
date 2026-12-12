---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# onto_itself()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:126)

```cpp
Frame3 onto_itself(const Primitive& p, std::mt19937_64& rng) {
  switch (p.onto) {
    case Onto::AnyTurn:
      return any_place(rng, 0.0);
    case Onto::AboutZ:
      return about_z(kTurnPi * any(rng));
    case Onto::HalfTurn:
      return half_turn(static_cast<int>(rng() % 3));
    case Onto::Along: {
      const Vec3 along{p.sizes[0], p.sizes[1], p.sizes[2]};
      const Vec3 n = along / norm(along);
      const Vec3 a = fg::any_perpendicular(n);
      const Vec3 b = cross(n, a);
      return about(n, kTurnPi * any(rng), (100.0 * any(rng)) * a + (100.0 * any(rng)) * b);
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Primitive]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[about()]] - `calls` [EXTRACTED]
- [[about_z()_1]] - `calls` [EXTRACTED]
- [[any_place()_3]] - `calls` [EXTRACTED]
- [[half_turn()]] - `calls` [EXTRACTED]
- [[mt19937_64_8]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279