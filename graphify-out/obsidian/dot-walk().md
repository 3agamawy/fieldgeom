---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1495"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_151
---

# .walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1495](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1495)

```cpp
  bool walk(Vec3 p, Vec3& where) const {
    int side = 0;
    double most = 0.0;
    int past = 0;
    for (int step = 0; step < 24 && past < 2; ++step) {
      const bool beyond = p.x < box_.lo.x || p.y < box_.lo.y || p.z < box_.lo.z ||
                          p.x > box_.hi.x || p.y > box_.hi.y || p.z > box_.hi.z;
      const FaceSetSample s = set_.eval(p, {true, false, false, false});
      int here = beyond ? 1 : 0;
      if (s.lower_ok && s.upper_ok && s.sign_by == SignBy::Features) {
        const int says = s.value.lo() > 0.0 ? 1 : (s.value.hi() < 0.0 ? -1 : 0);
        if (here != 0 && says == -here) {
          where = p;
          return true;
        }
        here = says != 0 ? says : here;
      }
      if (here != 0 && side == -here) {
        where = p;
        return true;
      }
      side = here != 0 ? here : side;
      const Vec3 away = p - s.closest.mid();
      const double length = norm(away);
      if (beyond || !s.has_closest || !(length > 0.0) || !(s.clear > 1e-6 * size_)) {
        return false;
      }
      // Past the place that is farthest from every face, two more looks are enough.
      past += s.clear > 1.01 * most ? 0 : 1;
      most = std::max(most, s.clear);
      p = p + (0.9 * s.clear / length) * away;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-look()]] - `calls` [EXTRACTED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_151