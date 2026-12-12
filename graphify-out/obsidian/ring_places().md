---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# ring_places()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:147)

```cpp
// Places on a round wall between two points of its axis, away from its ends.
std::vector<Vec3> ring_places(const Vec3& from, const Vec3& to, double radius) {
  std::vector<Vec3> out;
  const Frame3 f = frame_along(from, to - from);
  const double height = norm(to - from);
  for (const double share : {0.25, 0.5, 0.75}) {
    for (int i = 0; i < kSectors; ++i) {
      const double angle = (i + kOffSeam) * kTurn / kSectors;
      out.push_back(from + share * height * f.z +
                    radius * (std::cos(angle) * f.x + std::sin(angle) * f.y));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[frame_along()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[status()]] - `calls` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172