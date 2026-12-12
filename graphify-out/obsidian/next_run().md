---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# next_run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:25)

```cpp
// The next stretch of the ray, from `from` on, that runs through full cells. False: there is none.
bool next_run(const Occupancy& o, const Ray& ray, double from, double& enter, double& leave) {
  if (o.cells == 0) return false;
  const Vec3 lo{o.first.i * o.side, o.first.j * o.side, o.first.k * o.side};
  const Vec3 hi{(o.first.i + static_cast<double>(o.nx)) * o.side,
                (o.first.j + static_cast<double>(o.ny)) * o.side,
                (o.first.k + static_cast<double>(o.nz)) * o.side};
  const double org[3] = {ray.origin.x, ray.origin.y, ray.origin.z};
  const double way[3] = {ray.way.x, ray.way.y, ray.way.z};
  const double low[3] = {lo.x, lo.y, lo.z};
  const double high[3] = {hi.x, hi.y, hi.z};
  double t0 = from;
  double t1 = kInf;
  for (int a = 0; a < 3; ++a) {
    if (way[a] == 0.0) {
      if (org[a] < low[a] || org[a] > high[a]) return false;
      continue;
    }
    double ta = (low[a] - org[a]) / way[a];
    double tb = (high[a] - org[a]) / way[a];
    if (ta > tb) std::swap(ta, tb);
    t0 = std::max(t0, ta);
    t1 = std::min(t1, tb);
  }
  if (!(t0 < t1)) return false;
  const double pad = 1e-6 * o.side;
  const std::int64_t count[3] = {o.nx, o.ny, o.nz};
  std::int64_t cell[3];
  std::int64_t step[3];
  double next[3];
  double delta[3];
  const double start = t0 + pad;
  for (int a = 0; a < 3; ++a) {
    const double at = org[a] + start * way[a];
    cell[a] = static_cast<std::int64_t>(std::floor((at - low[a]) / o.side));
    cell[a] = std::clamp<std::int64_t>(cell[a], 0, count[a] - 1);
    if (way[a] > 0.0) {
      step[a] = 1;
      next[a] = (low[a] + static_cast<double>(cell[a] + 1) * o.side - org[a]) / way[a];
      delta[a] = o.side / way[a];
    } else if (way[a] < 0.0) {
      step[a] = -1;
      next[a] = (low[a] + static_cast<double>(cell[a]) * o.side - org[a]) / way[a];
      delta[a] = -o.side / way[a];
    } else {
      step[a] = 0;
      next[a] = kInf;
      delta[a] = kInf;
    }
  }
  bool in_run = false;
  double t = t0;
  for (;;) {
    const int a = next[0] <= next[1] ? (next[0] <= next[2] ? 0 : 2) : (next[1] <= next[2] ? 1 : 2);
    const double out = std::min(next[a], t1);
    const bool full =
        o.full[static_cast<std::size_t>((cell[2] * count[1] + cell[1]) * count[0] + cell[0])] != 0;
    if (full) {
      if (!in_run) {
        enter = std::max(from, t - pad);
        in_run = true;
      }
      leave = out + pad;
    } else if (in_run) {
      return true;
    }
    if (!(next[a] < t1)) break;
    t = next[a];
    next[a] += delta[a];
    cell[a] += step[a];
    if (cell[a] < 0 || cell[a] >= count[a]) break;
  }
  return in_run;
}
```
<!-- context:end -->

## Connections
- [[Occupancy]] - `references` [EXTRACTED]
- [[Ray_4]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345