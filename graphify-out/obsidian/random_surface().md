---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L335"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# random_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:335](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:335)

```cpp
Surface random_surface(std::mt19937_64& rng, SurfaceKind kind) {
  Surface s;
  s.kind = kind;
  s.frame = random_frame(rng, 20.0);
  const double r = between(rng, 0.5, 12.0);
  switch (kind) {
    case SurfaceKind::Cone:
      s.params = {r, between(rng, 0.1, 1.3), 0.0, 0.0};
      break;
    case SurfaceKind::Torus:
      s.params = {r + between(rng, 0.5, 15.0), r, 0.0, 0.0};
      break;
    default:
      s.params = {r, 0.0, 0.0, 0.0};
      break;
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Surface_3]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders