---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# collect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:215](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:215)

```cpp
void collect(const Term& t, OwnVectors& own, std::vector<Vec3>& points, double& radius) {
  for (const Term& i : t.in) collect(i, own, points, radius);
  if (t.op != Op::Leaf) return;
  if (t.kind == Kind::Plane) {
    own.pointers.push_back({1, t.at.z});
  } else {
    radius = std::max({radius, t.size[0], t.size[1], t.size[2]});
  }
  points_of(t, points);
  for (const Vec3& v : {t.at.z, t.at.x, t.at.y}) own.spare.push_back(v);
}
```
<!-- context:end -->

## Connections
- [[OwnVectors]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[collect()_1]] - `calls` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[points_of()]] - `calls` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224