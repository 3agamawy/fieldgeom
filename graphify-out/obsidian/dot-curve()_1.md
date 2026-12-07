---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L591"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:591](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:591)

```cpp
  // The part of a line or circle edge between its ends, for points within X of `from`. `across`
  // is the stored normal at a point of the edge. Returns false when no such point has its nearest
  // point of the curve on the edge. `votes`: no face word, and not counted.
  template <class Across>
  bool curve(const PEdge& e, const Vec3& from, double X, bool vote, std::uint32_t face,
             const Across& across, bool& whole, double& radii) {
    const Stretch& st = e.st;
    const Vec3 l = to_local(st.frame, from);
    const auto start = [&](std::uint32_t kind, std::uint32_t flags) {
      if (vote) {
        put_word(kind | flags << 4);
      } else {
        head(kind, flags, 0, face);
      }
    };
    if (st.kind == CurveKind::Line) {
      const double t0 = st.t0 - l.x;
      const double t1 = st.t1 - l.x;
      if (t0 > X || t1 < -X) {
        return false;
      }
      whole = t0 < -X && t1 > X;
      start(brick::kLine, 0);
      put((-l.y) * st.frame.y + (-l.z) * st.frame.z);
      put(st.frame.x);
      put(t0);
      put(t1);
      put(across(st.frame.origin + (0.5 * (st.t0 + st.t1)) * st.frame.x));
      return true;
    }
    const Tri on = std::isfinite(X)
                       ? on_stretch(st, Interval(l.x - X, l.x + X), Interval(l.y - X, l.y + X))
                       : (st.sweep == Sweep::Full ? Tri::Yes : Tri::Maybe);
    if (on == Tri::No) {
      return false;
    }
    whole = on == Tri::Yes;
    std::uint32_t flags = 0;
    if (!whole) {
      flags = st.sweep == Sweep::Minor  ? brick::kArcMinor
              : st.sweep == Sweep::Half ? brick::kArcHalf
                                        : brick::kArcMajor;
    }
    const std::size_t at = words.size();
    start(brick::kCircle, flags);
    flags |= axis(st.frame, st.a, from, X, true, radii);
    const std::uint32_t full = brick::kCircle | flags << 4;
    std::memcpy(&words[at], &full, 4);
    put(l.z);
    // A circle on one of the five surfaces is a place where the surface keeps its angle to the
    // circle's axis. Where it does not, the two ends of the stretch tell different things.
    const auto turned = [&](const Dir2& t) {
      const double len = std::hypot(t.c, t.s);
      const Vec3 r = (t.c / len) * st.frame.x + (t.s / len) * st.frame.y;
      const Vec3 n = across(st.frame.origin + st.a * r);
      return Vec3{dot(n, r), dot(n, st.frame.z), norm(n)};
    };
    const Vec3 one = turned(st.d0);
    const Vec3 two = turned({-st.d0.s, st.d0.c});
    const bool steady =
        norm(one - two) < 1e-5 && std::fabs(std::hypot(one.x, one.y) - one.z) < 1e-5;
    put(steady ? one.x : 0.0);
    put(steady ? one.y : 0.0);
    if (!whole) {
      const auto way = [&](const Dir2& t) { return unit(t.c * st.frame.x + t.s * st.frame.y); };
      put(cross(st.frame.z, way(st.d0)));
      put(st.frame.origin + st.a * way(st.d0) - from);
      put(cross(way(st.d1), st.frame.z));
      put(st.frame.origin + st.a * way(st.d1) - from);
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-axis()]] - `calls` [EXTRACTED]
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[dot-head()]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[dot-put_word()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[on_stretch()]] - `calls` [INFERRED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89