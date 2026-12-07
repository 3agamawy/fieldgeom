---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L522"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .link()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:522](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:522)

```cpp
  // One link relative to `from`, for points within X of it. `normal`: at its middle.
  void link(const Link& k, const Vec3& from, double X, bool vote, std::uint32_t face,
            const Vec3& normal, double& radii) {
    const std::uint32_t past = brick::kLoose | (k.past_start ? brick::kPastStart : 0U) |
                               (k.past_end ? brick::kPastEnd : 0U);
    const auto start = [&](std::uint32_t kind, std::uint32_t flags) {
      if (vote) {
        put_word(kind | flags << 4);
      } else {
        head(kind, flags, 0, face);
      }
    };
    const Vec3 chord = k.arc.to - k.arc.from;
    if (!(k.arc.radius > 0.0)) {
      const double len = norm(chord);
      const Vec3 u = chord / len;
      const double t = dot(from - k.arc.from, u);
      start(brick::kLine, past);
      put(k.arc.from + t * u - from);
      put(u);
      put(-t);
      put(len - t);
      put(normal);
      return;
    }
    const Vec3 r0 = unit(k.arc.from - k.arc.centre);
    const Vec3 r1 = unit(k.arc.to - k.arc.centre);
    const Frame3 f{k.arc.centre, r0, cross(k.arc.axis, r0), k.arc.axis};
    const bool direct = norm(Vec3{to_local(f, from).x, to_local(f, from).y, 0.0}) < 4.0 * X;
    start(brick::kCircle, past | brick::kArcMinor | (direct ? brick::kDirect : 0U));
    axis(f, k.arc.radius, from, X, true, radii);
    put(to_local(f, from).z);
    put(dot(normal, unit(k.middle - k.arc.centre)));
    put(dot(normal, k.arc.axis));
    put(cross(k.arc.axis, r0));
    put(k.arc.from - from);
    put(cross(r1, k.arc.axis));
    put(k.arc.to - from);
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
- [[Link]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89