---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 136"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# highest_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:127)

```cpp
Highest highest_point(const compile::Program& program, const Box3& window, double width,
                      std::uint64_t most_boxes) {
  struct Entry {
    Box3 box;
    std::uint64_t seq = 0;
  };
  // The box that reaches highest first. Of two that reach as high, the older one: the order is
  // fixed, so the answer is the same on every run.
  const auto later = [](const Entry& a, const Entry& b) {
    return a.box.hi.z != b.box.hi.z ? a.box.hi.z < b.box.hi.z : a.seq > b.seq;
  };
  std::priority_queue<Entry, std::vector<Entry>, decltype(later)> open(later);
  constexpr double kInf = std::numeric_limits<double>::infinity();
  Highest out;
  double best = -kInf;   // a box certainly in the shape reaches this high
  double above = -kInf;  // nothing of the shape is above this
  std::uint64_t seq = 0;
  open.push({window, seq++});
  while (!open.empty()) {
    const Entry e = open.top();
    if (e.box.hi.z <= best) {
      break;  // every box left ends below what is known
    }
    if (e.box.hi.z - best <= width || out.boxes >= most_boxes) {
      above = std::max(above, e.box.hi.z);
      out.complete = e.box.hi.z - best <= width;
      break;
    }
    open.pop();
    ++out.boxes;
    out.last = e.box;
    const Interval r = eval::field_range(program, IVec3(e.box));
    if (r.lo() > 0.0) {
      continue;  // certainly outside
    }
    const Vec3 mid = IVec3(e.box).mid();
    if (r.hi() <= 0.0) {
      if (e.box.hi.z > best) {
        best = e.box.hi.z;
        out.at = {mid.x, mid.y, e.box.hi.z};
      }
      continue;
    }
    // The box is partly in the shape, as far as its range tells. A point of its floor that is
    // certainly in the shape raises the height known so far: the range at that one point says
    // so, and nothing else is taken from it.
    if (e.box.lo.z > best) {
      const Vec3 floor{mid.x, mid.y, e.box.lo.z};
      if (eval::field_range(program, IVec3(floor)).hi() <= 0.0) {
        best = e.box.lo.z;
        out.at = floor;
      }
    }
    // Split the side that the range over the box owes most to: the one whose flattening, to
    // the middle plane of the box, narrows the range most. A side that cannot be halved any more
    // is left alone. With nothing to tell the sides apart, the longest one.
    const double lo[3] = {e.box.lo.x, e.box.lo.y, e.box.lo.z};
    const double hi[3] = {e.box.hi.x, e.box.hi.y, e.box.hi.z};
    const double full = r.hi() - r.lo();
    int cut = -1;
    double most = 0.0;
    for (int pass = 0; pass < 2 && cut < 0; ++pass) {
      for (int d = 0; d < 3; ++d) {
        const double half = 0.5 * (lo[d] + hi[d]);
        if (!(lo[d] < half && half < hi[d])) continue;
        double gain = hi[d] - lo[d];
        if (pass == 0) {
          Box3 flat = e.box;
          (d == 0 ? flat.lo.x : d == 1 ? flat.lo.y : flat.lo.z) = half;
          (d == 0 ? flat.hi.x : d == 1 ? flat.hi.y : flat.hi.z) = half;
          const Interval thin = eval::field_range(program, IVec3(flat));
          gain = full - (thin.hi() - thin.lo());
        }
        if (std::isfinite(gain) && gain > most) {
          most = gain;
          cut = d;
        }
      }
    }
    if (cut < 0) {
```
*… 22 more lines: [src/query/query.cpp:127-228](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:127)*
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[C1. The cusp]] - `references` [INFERRED]
- [[C1. The cusp, and the tests that belong to sweeps]] - `references` [INFERRED]
- [[Every file changed or added in this milestone]] - `references` [INFERRED]
- [[Highest]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136