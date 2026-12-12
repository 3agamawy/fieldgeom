---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 153"
location: "L1465"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_153
---

# .one_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1465](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1465)

```cpp
  // The two places `off` from `at` on either side, when nothing is nearer to them than `at`:
  // in the boundary of a solid one is inside and the other outside. Where they are on the same
  // side, the same is asked `off` beside `at` in four directions along the surface, so that only
  // flat pieces that lie on top of each other count. Where a solid touches itself along a line
  // (an edge it has there), or a round face rests on another, the places beside are nearer to the
  // surface than `off`, and nothing is found.
  bool one_side(const Vec3& at, const Vec3& way, double off, Vec3& where) const {
    const auto same = [&](const Vec3& on) {
      int sides[2] = {0, 0};
      for (int k = 0; k < 2; ++k) {
        const FaceSetSample s =
            set_.eval(on + (k == 0 ? off : -off) * way, {true, false, false, false});
        if (!s.lower_ok || !s.upper_ok || !(s.clear >= (1.0 - 1e-6) * off) ||
            (s.sign_by != SignBy::Features && s.sign_by != SignBy::Rays)) {
          return false;
        }
        sides[k] = s.value.lo() > 0.0 ? 1 : (s.value.hi() < 0.0 ? -1 : 0);
      }
      return sides[0] != 0 && sides[0] == sides[1];
    };
    if (!same(at)) {
      return false;
    }
    const Vec3 a = std::fabs(way.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
    const Vec3 c = cross(way, a);
    const Vec3 t1 = c / norm(c);
    const Vec3 t2 = cross(way, t1);
    for (const Vec3& t : {t1, -t1, t2, -t2}) {
      if (!same(at + off * t)) {
        return false;
      }
    }
    where = at;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-look()]] - `calls` [EXTRACTED]
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_153