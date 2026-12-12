---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L663"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .meet_somehow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:663](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:663)

```cpp
  // Any other curve: the pieces of space that it can be in.
  void meet_somehow(const Surface& a, const Surface& b) {
    if (a.step == b.step) return;  // the faces of one shape meet in lines and circles, or touch
    struct Part {
      Vec3 c;
      Vec3 half;
    };
    std::vector<Part> parts{{middle_, 0.5 * (box_.hi - box_.lo) + Vec3{1e-3, 1e-3, 1e-3}}};
    std::vector<Part> next;
    while (!parts.empty() && parts.size() <= 48 && norm(parts[0].half) > 0.02) {
      next.clear();
      for (const Part& p : parts) {
        const Vec3 h = p.half;
        const bool x = h.x >= h.y && h.x >= h.z;
        const bool y = !x && h.y >= h.z;
        const Vec3 to{x ? 0.5 * h.x : 0.0, y ? 0.5 * h.y : 0.0, x || y ? 0.0 : 0.5 * h.z};
        for (const double side : {-1.0, 1.0}) {
          const Part half{p.c + side * to, h - to};
          const double reach = norm(half.half);
          if (std::max({far_from(a, half.c), far_from(b, half.c), off_face(a, half.c),
                        off_face(b, half.c)}) <= reach &&
              clear_around(half.c, a.step, b.step, 1.001 * reach, all_) <= reach) {
            next.push_back(half);
          }
        }
      }
      parts.swap(next);
    }
    for (const Part& p : parts) {
      f::Edge e = blank(p.c, f::kSpace, a, b);
      e.step = std::min(a.step, b.step);
      e.other = std::max(a.step, b.step);
      e.radius = static_cast<float>(norm(p.half) * (1.0 + 1e-6));
      formula_.edges.push_back(e);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-blank()]] - `calls` [EXTRACTED]
- [[dot-clear_around()]] - `calls` [EXTRACTED]
- [[dot-far_from()]] - `calls` [EXTRACTED]
- [[dot-off_face()]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28