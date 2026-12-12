---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# wall_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:272)

```cpp
// ------------------------------------------------------------------------------ wall thickness
Wall wall_at(const Body& body, const Vec3& p, double farthest, double reach) {
  Wall out;
  if (body.program == nullptr || body.evaluator == nullptr || !(farthest > 0.0)) {
    out.why = "there is no body, or no distance to look within";
    return out;
  }
  const eval::Detail at = eval::evaluate(*body.program, p);
  if (at.sample.status == eval::Status::Unknown ||
      !(std::abs(at.sample.value) <= reach + at.sample.error_bound)) {
    out.why = "the point is not on the surface";
    return out;
  }
  const Vec3 n = unit(at.sample.gradient);
  if (!(norm(n) > 0.5)) {
    out.why = "the surface has no direction at the point";
    return out;
  }
  out.from = at.has_closest ? at.closest.mid() : p - at.sample.value * n;
  out.face = at.sample.patch;
  const double scale = size_of(*body.program);
  const double hit = 1e-9 * scale;
  const double start = 4.0 * hit;
  const Line line{out.from - start * n, -1.0 * n, farthest};
  std::vector<Stop> stops;
  std::uint64_t asked = 0;
  follow(body, std::span<const Line>(&line, 1), hit, true, stops, asked, null_job_context());
  const Stop& stop = stops[0];
  if (stop.first < 0.5 * start) {
    out.why = "the point is at an edge: the way in runs along another face";
    return out;
  }
  if (!stop.met) {
    out.why = "no other face within the distance looked at";
    return out;
  }
  if (stop.unsure) {
    out.why = "the field has no answer on the way through";
    return out;
  }
  // The line is now within `hit` of the far face. Step on until it is certainly out, then halve.
  double lo = stop.t;
  double hi = stop.t;
  eval::Sample last = stop.sample;
  double step = 2.0 * hit;
  bool out_of_it = false;
  for (int i = 0; i < 60 && !out_of_it; ++i) {
    hi = lo + step;
    const eval::Detail d = eval::evaluate(*body.program, line.origin + hi * line.way);
    if (d.sample.status != eval::Status::Unknown && d.sample.value > d.sample.error_bound) {
      out_of_it = true;
      last = d.sample;
    } else {
      step *= 2.0;
    }
  }
  if (!out_of_it) {
    out.why = "the far face was not passed";
    return out;
  }
  for (int i = 0; i < 80 && hi - lo > 1e-13 * scale; ++i) {
    const double mid = 0.5 * (lo + hi);
    const eval::Detail d = eval::evaluate(*body.program, line.origin + mid * line.way);
    if (d.sample.value > 0.0) {
      hi = mid;
      last = d.sample;
    } else {
      lo = mid;
    }
  }
  out.found = true;
  out.thickness = start + 0.5 * (lo + hi);
  out.bound =
      0.5 * (hi - lo) + at.sample.error_bound + last.error_bound + std::abs(at.sample.value);
  out.to = line.origin + (0.5 * (lo + hi)) * line.way;
  out.opposite = last.patch;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[Body_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Wall_2]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[null_job_context()]] - `calls` [INFERRED]
- [[size_of()_1]] - `calls` [EXTRACTED]
- [[unit()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211