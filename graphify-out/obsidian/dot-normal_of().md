---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L431"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .normal_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:431](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:431)

```cpp
  // The stored normal of a line or circle, from what `across` says at a point of it.
  template <class Across>
  static Vec3 normal_of(const Stretch& st, const Across& across) {
    if (st.kind == CurveKind::Line) {
      return across(st.frame.origin + (0.5 * (st.t0 + st.t1)) * st.frame.x);
    }
    // A circle on one of the five surfaces is a place where the surface keeps its angle to the
    // circle's axis. Where it does not, two places of the circle tell different things.
    const auto turned = [&](const Dir2& t) {
      const Vec3 r = unit(t.c * st.frame.x + t.s * st.frame.y);
      const Vec3 n = across(st.frame.origin + st.a * r);
      return Vec3{dot(n, r), dot(n, st.frame.z), norm(n)};
    };
    const Vec3 one = turned(st.d0);
    const Vec3 two = turned({-st.d0.s, st.d0.c});
    const bool steady = norm(one - two) < 1e-5 && std::fabs(hypot2(one.x, one.y) - one.z) < 1e-5;
    return steady ? Vec3{one.x, one.y, 0.0} : Vec3{};
  }
```
<!-- context:end -->

## Connections
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[unit()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157