---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L402"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::gaps_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::gaps_near` · in [[face_set.cpp]] · [src/brep/face_set.cpp:402](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:402)

```cpp
double FaceSet::gaps_near(const Vec3& p, double upper) const {
  const Data& d = *data_;
  // A face can be the nearest of the solid the file means only if its stated distance is within
  // what the gaps of the whole solid add of the nearest one's (docs/specs/P2.md, section 14).
  const double reach = upper + d.slack + 64.0 * 2.3e-16 * (norm(p) + d.reach);
  if (!(reach < kInf)) {
    return d.slack;
  }
  // The faces are sorted by their gaps, largest first: the first within reach has the largest.
  // Past kMostLooks of them the next one's gap is taken, which is no smaller than what is left.
  constexpr std::size_t kMostLooks = 32;
  double gap = 0.0;
  for (std::size_t i = 0; i < d.loose.size(); ++i) {
    if (i == kMostLooks || box_distance(d.loose[i].box, p) <= reach) {
      gap = d.loose[i].gap;
      break;
    }
  }
  return std::min(d.slack, 2.0 * gap + 64.0 * 2.3e-16 * (1.0 + d.reach));
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17