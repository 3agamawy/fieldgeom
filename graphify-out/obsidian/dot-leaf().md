---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 184"
location: "L184"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:184](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:184)

```cpp
  Numbers leaf(const Term& t, int sign, double grow) const {
    Numbers out{static_cast<std::int64_t>(t.kind), sign, steps(grow)};
    if (t.kind == Kind::Plane) {
      const Vec3 n = t.at.z;
      for (const Vec3& axis : {frame->x, frame->y, frame->z})
        out.push_back(steps(reach * dot(n, axis)));
      out.push_back(steps(dot(n, t.at.origin - frame->origin)));
      return out;
    }
    if (t.kind == Kind::FaceSet) {
      for (const std::uint8_t b : t.solid.hash) out.push_back(b);
    } else if (t.kind == Kind::Torus) {
      out.push_back(steps(2.0 * t.size[1]));
    } else if (t.kind != Kind::Box && t.kind != Kind::Cone) {
      out.push_back(steps(2.0 * t.size[0]));
    }
    std::vector<Vec3> points;
    points_of(t, points);
    std::vector<std::array<std::int64_t, 4>> seen;
    for (std::size_t i = 0; i < points.size(); ++i) {
      const Vec3 p = to_local(*frame, points[i]);
      // Each end of a cone has a size of its own.
      seen.push_back(
          {steps(p.x), steps(p.y), steps(p.z), t.kind == Kind::Cone ? steps(2.0 * t.size[i]) : 0});
    }
    if (t.kind != Kind::FaceSet) std::sort(seen.begin(), seen.end());
    for (const auto& p : seen) out.insert(out.end(), p.begin(), p.end());
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[Counter_1]] - `method` [EXTRACTED]
- [[Numbers_1]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[points_of()]] - `calls` [EXTRACTED]
- [[steps()_1]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_184