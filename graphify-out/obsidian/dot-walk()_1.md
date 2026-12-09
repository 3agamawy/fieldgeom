---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L308"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:308](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:308)

```cpp
  // The pieces of a curve that can be edges. `at`: the place after so many millimetres.
  template <class At>
  std::vector<Piece> walk(const At& at, double length, const Surface& a, const Surface& b) const {
    std::vector<Piece> kept;
    const double hop = std::max(length / 24.0, 4.0 * kStop);
    // What matters on the stretch that was asked about last.
    const bool many = view_.count > f::kMostActive;
    const double stretch = many ? length : length / 6.0;
    double middle = -length;
    f::Active in = all_;
    const auto clear_at = [&](double s, double reach) {
      const Vec3 w = at(s);
      const double off = std::max(off_face(a, w), off_face(b, w));
      if (off > 1e-2) return off;
      if (!many && std::fabs(s - middle) > 0.5 * stretch) {
        middle = s;
        in = active(w, 0.5 * stretch + 2.0 * reach, all_);
      }
      if (!many && !both(in, a.step, b.step)) return std::max(off, reach);
      return std::max(off, clear_around(w, a.step, b.step, reach, in));
    };
    double s = 0.0;
    double last = 0.0;  // the last place that counts as on the part
    bool on = false;
    while (true) {
      const double clear = clear_at(s, 0.25 * hop);
      if (clear <= kStop) {
        if (!on) kept.push_back({s, s});
        on = true;
        last = s;
        kept.back().to = s;
        if (s >= length) break;
        s = std::min(length, s + hop);
        continue;
      }
      if (on) {  // the piece ends between `last` and here
        double end = s - clear;
        while (end > last) {
          const double more = clear_at(end, 2.0 * kStop);
          if (more <= kStop) break;
          end -= more;
        }
        kept.back().to = std::max(end, last);
        on = false;
      }
      if (s >= length) break;
      s = std::min(length, s + clear);
    }
    return kept;
  }
```
<!-- context:end -->

## Connections
- [[dot-active()]] - `calls` [EXTRACTED]
- [[dot-both()]] - `calls` [EXTRACTED]
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-clear_around()]] - `calls` [EXTRACTED]
- [[dot-line()_1]] - `calls` [EXTRACTED]
- [[dot-off_face()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Piece_4]] - `references` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[vector_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240