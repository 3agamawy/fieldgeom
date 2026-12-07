---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L503"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# roots()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:503](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:503)

```cpp
void roots(std::span<const Interval> c, double lo, double hi, std::vector<Root>& out) {
  out.clear();
  if (c.empty() || !(lo <= hi)) {
    return;
  }
  if (c.size() == 1) {
    if (c[0].contains(0.0)) {
      out.push_back({Interval(lo, hi), false});
    }
    return;
  }
  // Below this width a piece that may hold several roots is given up as one enclosure. Roots
  // that run together (a double or triple root) are met here: around them the polynomial is too
  // flat to tell them apart, and a handful of such pieces covers the place.
  const double tiny = 1e-6 * std::max(hi - lo, std::numeric_limits<double>::min());
  constexpr int kBudget = 4000;
  struct Piece {
    double lo, hi;
  };
  std::vector<Piece> stack{{lo, hi}};
  int work = 0;
  while (!stack.empty()) {
    const Piece piece = stack.back();
    stack.pop_back();
    const Interval x(piece.lo, piece.hi);
    const Interval value = horner(c, x);
    if (value.lo() > 0.0 || value.hi() < 0.0) {
      continue;
    }
    if (++work > kBudget) {
      // Too many pieces: whatever is left is handed out as it is. Still nothing is lost.
      out.push_back({x, false});
      for (std::size_t i = stack.size(); i-- > 0;) {
        out.push_back({Interval(stack[i].lo, stack[i].hi), false});
      }
      return;
    }
    const Interval slope = horner_slope(c, x);
    if (slope.lo() > 0.0 || slope.hi() < 0.0) {
      // Rising or falling throughout: at most one root. The interval Newton step closes in on
      // it, and a step that lands strictly inside proves that it exists.
      Interval at = x;
      bool proved = false;
      bool empty = false;
      for (int i = 0; i < 80; ++i) {
        const Interval mid(at.mid());
        const Interval step = mid - horner(c, mid) / horner_slope(c, at);
        proved = proved || (step.lo() > at.lo() && step.hi() < at.hi());
        const double before = at.hi() - at.lo();
        if (!intersect(at, step)) {
          empty = true;
          break;
        }
        if (!(at.hi() - at.lo() < 0.5 * before)) {
          break;
        }
      }
      if (!empty) {
        out.push_back({at, proved});
      }
      continue;
    }
    if (piece.hi - piece.lo <= tiny) {
      out.push_back({x, false});
      continue;
    }
    const double mid = x.mid();
    stack.push_back({mid, piece.hi});
    stack.push_back({piece.lo, mid});
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Root]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[horner()]] - `calls` [EXTRACTED]
- [[horner_slope()]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[ray_hits()]] - `calls` [EXTRACTED]
- [[span_2]] - `references` [EXTRACTED]
- [[vector_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan