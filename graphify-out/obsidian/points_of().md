---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# points_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:114)

```cpp
// The points that say where a leaf is and how it is turned. A leaf looks the same from all the
// directions that leave them where they are, or change them with each other.
void points_of(const Term& t, std::vector<Vec3>& out) {
  const Frame3& f = t.at;
  const auto pair = [&](Vec3 v) {
    out.push_back(f.origin - v);
    out.push_back(f.origin + v);
  };
  switch (t.kind) {
    case Kind::Sphere:
      out.push_back(f.origin);
      break;
    case Kind::Box:
      pair(t.size[0] * f.x);
      pair(t.size[1] * f.y);
      pair(t.size[2] * f.z);
      break;
    case Kind::Cylinder:
    case Kind::Capsule:
      pair(t.size[1] * f.z);
      break;
    case Kind::Cone:
      pair(t.size[2] * f.z);
      break;
    case Kind::Torus:
      pair(t.size[0] * f.z);
      break;
    case Kind::FaceSet:
      for (const Vec3 v : {Vec3{}, f.x, f.y, f.z}) out.push_back(f.origin + t.size[0] * v);
      break;
    default:
      break;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()]] - `calls` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[collect()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[vector_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224