---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L525"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# reach()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:525](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:525)

```cpp
Reach reach(const Body& part, const Body& fixture, std::span<const view::Witness> points,
            const Vec3& way, const ReachOptions& options, JobContext& job) {
  Reach out;
  out.way = unit(way);
  if (part.program == nullptr || part.evaluator == nullptr || !(norm(out.way) > 0.5)) {
    out.note = "a part and a direction are needed";
    return out;
  }
  const bool held = fixture.program != nullptr && fixture.evaluator != nullptr;
  const double lift = options.lift > 0.0 ? options.lift : size_of(*part.program) / 500.0;
  out.lift = lift;
  // The directions: the axis, and the others evenly round a cone.
  std::vector<Vec3> ways{out.way};
  if (options.rays > 1 && options.cone > 0.0) {
    const Vec3 other = std::abs(out.way.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
    const Vec3 u = unit(cross(out.way, other));
    const Vec3 v = cross(out.way, u);
    const double open = options.cone * std::numbers::pi / 180.0;
    for (std::uint32_t i = 0; i + 1 < options.rays; ++i) {
      const double turn = 2.0 * std::numbers::pi * i / (options.rays - 1);
      ways.push_back(unit(std::cos(open) * out.way +
                          std::sin(open) * (std::cos(turn) * u + std::sin(turn) * v)));
    }
  }
  Box3 all = part.program->bounds;
  if (held) {
    const Box3& f = fixture.program->bounds;
    all.lo = {std::min(all.lo.x, f.lo.x), std::min(all.lo.y, f.lo.y), std::min(all.lo.z, f.lo.z)};
    all.hi = {std::max(all.hi.x, f.hi.x), std::max(all.hi.y, f.hi.y), std::max(all.hi.z, f.hi.z)};
  }
  if (!std::isfinite(norm(all.hi - all.lo))) {
    out.note = "a body has no end";
    return out;
  }
  all.lo = all.lo - Vec3{lift, lift, lift};
  all.hi = all.hi + Vec3{lift, lift, lift};

  const double hit = 0.25 * lift;
  // Where the lines of a point start: a lift's width in front of it. Where something else is
  // nearer to that place than the point's own face (the floor at the foot of a wall), the place
  // moves away from it as well, so that no line runs along a face it only touches. A place in
  // the material is no start, and the straight way from the start back to the point must be
  // free: otherwise a thin wall in front of the point would be stepped over.
  std::vector<Vec3> from(points.size());
  std::vector<char> blocked(points.size(), 0);
  for (std::size_t i = 0; i < points.size(); ++i) {
    from[i] = points[i].point + lift * unit(points[i].normal);
  }
  {
    std::vector<eval::Sample> there;
    ask(*part.evaluator, from, true, there, out.asked);
    std::vector<Vec3> starts;
    std::vector<Vec3> ends;
    std::vector<std::size_t> which;
    for (std::size_t i = 0; i < points.size(); ++i) {
      const eval::Sample& f = there[i];
      if (f.status == eval::Status::Unknown || !(f.value >= 0.0)) {
        blocked[i] = 1;
        continue;
      }
      if (f.value >= lift * (1.0 - 1e-6))
        continue;  // a free ball round the start touches the point
      if (norm(f.gradient) > 0.5) from[i] = from[i] + (lift - f.value) * f.gradient;
      starts.push_back(from[i]);
      ends.push_back(points[i].point);
      which.push_back(i);
    }
    free_ways(part, starts, ends, hit, which, blocked, out.asked, job);
    if (held && !job.cancelled()) {
      starts.clear();
      ends.clear();
      which.clear();
      for (std::size_t i = 0; i < points.size(); ++i) {
        if (blocked[i] != 0) continue;
        starts.push_back(from[i]);
        ends.push_back(points[i].point);
        which.push_back(i);
      }
      free_ways(fixture, starts, ends, hit, which, blocked, out.asked, job);
    }
```
*… 49 more lines: [src/dfm/dfm.cpp:525-653](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:525)*
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[Body_3]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[ReachOptions]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness_3]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_2]] - `calls` [EXTRACTED]
- [[free_ways()]] - `calls` [EXTRACTED]
- [[leaves()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[size_of()_1]] - `calls` [EXTRACTED]
- [[span_18]] - `references` [EXTRACTED]
- [[unit()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211