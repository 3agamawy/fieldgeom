---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# assembly_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:126)

```cpp
// Points all over a box twice the size of the assembly, and points near the two large faces of
// the plate (z = 0 and z = 8) over each part, where the parts touch.
std::vector<Vec3> assembly_points(const std::vector<RefPart>& parts, std::mt19937_64& rng,
                                  int count) {
  const Box3 all = box_of(parts);
  const Vec3 centre = 0.5 * (all.lo + all.hi);
  const Vec3 half = all.hi - centre;
  std::vector<Vec3> out;
  for (int i = 0; i < count; ++i) {
    if (i % 2 == 0) {
      out.push_back(centre + Vec3{2 * half.x * between(rng, -1, 1),
                                  2 * half.y * between(rng, -1, 1),
                                  2 * half.z * between(rng, -1, 1)});
      continue;
    }
    const Box3& b = parts[rng() % parts.size()].program->bounds;
    const double face = (rng() % 2 == 0) ? 0.0 : 8.0;
    const double off = std::pow(10.0, between(rng, -5.0, 0.3)) * ((rng() % 2 == 0) ? 1.0 : -1.0);
    out.push_back({between(rng, b.lo.x - 1.0, b.hi.x + 1.0),
                   between(rng, b.lo.y - 1.0, b.hi.y + 1.0), face + off});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[RefPart]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts