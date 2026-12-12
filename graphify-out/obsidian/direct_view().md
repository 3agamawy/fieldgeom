---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# direct_view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:192](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:192)

```cpp
DirectView direct_view(const compile::Program& program, const eval::Evaluator& evaluator,
                       const Occupancy& occupancy, const Camera& camera,
                       const DirectOptions& options, JobContext& job) {
  DirectView out;
  if (!valid(camera)) {
    out.note = "the camera describes no picture";
    return out;
  }
  double tolerance = options.tolerance;
  if (!(tolerance > 0.0) || !std::isfinite(tolerance)) {
    const Box3& b = program.bounds;
    tolerance = b.is_finite() ? norm(b.hi - b.lo) / 4000.0 : 0.0;
  }
  if (!(tolerance > 0.0)) {
    out.note = "the shape has no size";
    return out;
  }
  const std::size_t pixels = std::size_t{camera.width} * camera.rows;
  out.width = camera.width;
  out.rows = camera.rows;
  out.tolerance = tolerance;
  out.hit.assign(pixels, Hit::None);
  out.t.assign(pixels, 0.0);
  out.within.assign(pixels, 0.0);
  out.normal.assign(pixels, Vec3{});
  out.patch.assign(pixels, kNoPatch);
  out.spans_used = options.spans && spans::possible(program);

  const double near = tolerance / 64.0;
  const double fine = tolerance / 4.0;
  const double beside = tolerance / 8.0;
  std::map<eval::PatchId, std::uint32_t> numbers;
  const auto number_of = [&](const eval::PatchId& patch) {
    const auto [it, added] = numbers.emplace(patch, static_cast<std::uint32_t>(out.patches.size()));
    if (added) out.patches.push_back(patch);
    return it->second;
  };
  const auto finish = [&](Walker& w, Hit hit, double t, double within, const eval::Sample* s) {
    if ((hit == Hit::Certified || hit == Hit::NotProven) && t > w.to) {
      w.mode = Mode::Done;  // the surface is met on the side that is taken away
      return;
    }
    out.hit[w.pixel] = hit;
    out.t[w.pixel] = t;
    out.within[w.pixel] = within;
    if (s != nullptr) {
      out.normal[w.pixel] = s->gradient;
      if (!s->patch.none()) out.patch[w.pixel] = number_of(s->patch);
    }
    if (hit == Hit::Certified || hit == Hit::NotProven) {
      ++(w.from_spans ? out.by_spans : out.by_steps);
    }
    w.mode = Mode::Done;
  };

  std::vector<Walker> walkers;
  walkers.reserve(pixels);
  spans::Tape tape;
  if (out.spans_used) tape = spans::prepare(program);
  // Sets a ray on its way from `w.from`. False: nothing is on its way. `fresh`: the field was not
  // asked about the ray yet.
  const auto begin = [&](Walker& w, bool fresh) {
    double enter = 0.0;
    if (!next_run(occupancy, w.ray, w.from, enter, w.leave) || enter > w.to) {
      if (fresh) ++out.skipped;
      return false;
    }
    w.mode = Mode::March;
    w.outside = -1.0;
    w.from_spans = false;
    w.start = enter;
    w.t = enter;
    if (out.spans_used) {
      const spans::Answer by_equations = spans::follow(tape, w.ray, enter, 4.0 * tolerance);
      if (by_equations.kind == spans::Kind::Miss) {
        ++out.cleared;  // the ray meets nothing, and that is no close call
        return false;
      }
      // The entry, when it is no close call and lies behind the start. The field confirms it.
      if (by_equations.kind == spans::Kind::Entry && by_equations.t - beside > enter) {
```
*… 247 more lines: [src/view/direct.cpp:192-518](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:192)*
<!-- context:end -->

## Connections
- [[dot-batch()_4]] - `calls` [INFERRED]
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-none()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Camera_4]] - `references` [EXTRACTED]
- [[DirectOptions]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[inside()_3]] - `calls` [EXTRACTED]
- [[next_run()]] - `calls` [EXTRACTED]
- [[no_bound()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[occupancy()]] - `references` [EXTRACTED]
- [[outside()_1]] - `calls` [EXTRACTED]
- [[ray_5]] - `calls` [EXTRACTED]
- [[valid()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_345