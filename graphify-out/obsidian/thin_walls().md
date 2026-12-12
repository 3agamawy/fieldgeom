---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L350"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# thin_walls()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:350](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:350)

```cpp
Walls thin_walls(const Body& body, std::span<const view::Witness> points, double under,
                 JobContext& job) {
  Walls out;
  out.under = under;
  if (body.program == nullptr || body.evaluator == nullptr || !(under > 0.0)) {
    out.note = "there is no body, or no thickness to look under";
    return out;
  }
  const double hit = 1e-5 * under;
  const double start = 4.0 * hit;
  // A point of the cache may lie as far from the surface as the cache's tolerance, which is
  // more than a line may start below it. So every point is first put on the surface, and the
  // field says there which way is in.
  std::vector<Vec3> on(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) on[i] = points[i].point;
  std::vector<eval::Sample> there;
  ask(*body.evaluator, on, true, there, out.asked);
  for (std::size_t i = 0; i < points.size(); ++i) {
    const eval::Sample& f = there[i];
    if (f.status == eval::Status::Unknown || !std::isfinite(f.value)) continue;
    if (norm(f.gradient) > 0.5) on[i] = on[i] - f.value * f.gradient;
  }
  ask(*body.evaluator, on, true, there, out.asked);
  std::vector<Line> lines;
  std::vector<std::size_t> which;
  lines.reserve(points.size());
  which.reserve(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) {
    const eval::Sample& f = there[i];
    const Vec3 n = unit(f.gradient);
    if (f.status == eval::Status::Unknown || !(std::abs(f.value) <= hit) || !(norm(n) > 0.5)) {
      ++out.skipped;  // not on the surface, or no direction there
      continue;
    }
    lines.push_back({on[i] - start * n, -1.0 * n, under});
    which.push_back(i);
  }
  std::vector<Stop> stops;
  follow(body, lines, hit, true, stops, out.asked, job);
  if (job.cancelled()) {
    out.note = "cancelled";
    return out;
  }
  out.points = points.size();
  std::map<std::uint64_t, ThinWall> by_face;
  for (std::size_t q = 0; q < lines.size(); ++q) {
    const std::size_t i = which[q];
    const Stop& s = stops[q];
    // A line that starts nearer to another face than to its own runs along that face (the
    // point is at an edge), and one the field lost has no answer: neither is a wall.
    if (s.first < 0.5 * start || s.unsure) {
      ++out.skipped;
      continue;
    }
    if (!s.met) continue;
    // The far face is within `hit` of where the line stopped, so the way through is this long,
    // give or take what a slanted far face adds.
    const double thickness = start + s.t + std::max(0.0, -s.sample.value);
    if (!(thickness <= under)) continue;
    ThinWall& w = by_face[points[i].patch.bits];
    if (w.points == 0 || thickness < w.least) {
      w.face = points[i].patch;
      w.opposite = s.sample.patch;
      w.least = thickness;
      w.bound = 4.0 * hit + std::abs(there[i].value) + there[i].error_bound + s.sample.error_bound;
      w.at = on[i];
    }
    ++w.points;
  }
  for (const auto& [bits, w] : by_face) out.thin.push_back(w);
  std::sort(out.thin.begin(), out.thin.end(), [](const ThinWall& x, const ThinWall& y) {
    return x.least != y.least ? x.least < y.least : x.face.bits < y.face.bits;
  });
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[Body_2]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Walls_1]] - `references` [EXTRACTED]
- [[Witness_3]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[span_16]] - `references` [EXTRACTED]
- [[unit()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211