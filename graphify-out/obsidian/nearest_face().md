---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 93"
location: "L443"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_93
---

# nearest_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:443](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:443)

```cpp
inline NearestFace nearest_face(const FaceCloud& cloud, Vec3 p) {
  // The nearest sample of every face, then the two nearest faces.
  NearestFace out;
  std::vector<std::pair<std::uint32_t, double>> best;
  for (const FacePoint& fp : cloud.points) {
    const double d2 = dot(p - fp.point, p - fp.point);
    auto it =
        std::find_if(best.begin(), best.end(), [&](const auto& b) { return b.first == fp.face; });
    if (it == best.end()) {
      best.emplace_back(fp.face, d2);
    } else {
      it->second = std::min(it->second, d2);
    }
  }
  for (const auto& b : best) {
    const double dist = std::sqrt(b.second);
    if (dist < out.distance) {
      out.other = out.distance;
      out.distance = dist;
      out.face = b.first;
    } else {
      out.other = std::min(out.other, dist);
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[FaceCloud]] - `references` [EXTRACTED]
- [[NearestFace]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_93