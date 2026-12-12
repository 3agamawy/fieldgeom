---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# direct.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/view/direct.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp) · 520 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (520 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/view/direct.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstddef>
> #include <map>
> #include <span>
> #include <utility>
>
> #include "spans.h"
>
> namespace fg::view {
>
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
>
> std::int32_t floor_div(std::int32_t v, std::int32_t by) {
>   const std::int32_t q = v / by;
>   return (v % by != 0 && (v < 0) != (by < 0)) ? q - 1 : q;
> }
>
> // The next stretch of the ray, from `from` on, that runs through full cells. False: there is none.
> bool next_run(const Occupancy& o, const Ray& ray, double from, double& enter, double& leave) {
>   if (o.cells == 0) return false;
>   const Vec3 lo{o.first.i * o.side, o.first.j * o.side, o.first.k * o.side};
>   const Vec3 hi{(o.first.i + static_cast<double>(o.nx)) * o.side,
>                 (o.first.j + static_cast<double>(o.ny)) * o.side,
>                 (o.first.k + static_cast<double>(o.nz)) * o.side};
>   const double org[3] = {ray.origin.x, ray.origin.y, ray.origin.z};
>   const double way[3] = {ray.way.x, ray.way.y, ray.way.z};
>   const double low[3] = {lo.x, lo.y, lo.z};
>   const double high[3] = {hi.x, hi.y, hi.z};
>   double t0 = from;
>   double t1 = kInf;
>   for (int a = 0; a < 3; ++a) {
>     if (way[a] == 0.0) {
>       if (org[a] < low[a] || org[a] > high[a]) return false;
>       continue;
>     }
>     double ta = (low[a] - org[a]) / way[a];
>     double tb = (high[a] - org[a]) / way[a];
>     if (ta > tb) std::swap(ta, tb);
>     t0 = std::max(t0, ta);
>     t1 = std::min(t1, tb);
>   }
>   if (!(t0 < t1)) return false;
>   const double pad = 1e-6 * o.side;
>   const std::int64_t count[3] = {o.nx, o.ny, o.nz};
>   std::int64_t cell[3];
>   std::int64_t step[3];
>   double next[3];
>   double delta[3];
>   const double start = t0 + pad;
>   for (int a = 0; a < 3; ++a) {
>     const double at = org[a] + start * way[a];
>     cell[a] = static_cast<std::int64_t>(std::floor((at - low[a]) / o.side));
>     cell[a] = std::clamp<std::int64_t>(cell[a], 0, count[a] - 1);
>     if (way[a] > 0.0) {
>       step[a] = 1;
>       next[a] = (low[a] + static_cast<double>(cell[a] + 1) * o.side - org[a]) / way[a];
>       delta[a] = o.side / way[a];
>     } else if (way[a] < 0.0) {
>       step[a] = -1;
>       next[a] = (low[a] + static_cast<double>(cell[a]) * o.side - org[a]) / way[a];
>       delta[a] = -o.side / way[a];
>     } else {
>       step[a] = 0;
>       next[a] = kInf;
>       delta[a] = kInf;
>     }
>   }
>   bool in_run = false;
>   double t = t0;
>   for (;;) {
>     const int a = next[0] <= next[1] ? (next[0] <= next[2] ? 0 : 2) : (next[1] <= next[2] ? 1 : 2);
>     const double out = std::min(next[a], t1);
>     const bool full =
>         o.full[static_cast<std::size_t>((cell[2] * count[1] + cell[1]) * count[0] + cell[0])] != 0;
>     if (full) {
>       if (!in_run) {
>         enter = std::max(from, t - pad);
>         in_run = true;
>       }
>       leave = out + pad;
>     } else if (in_run) {
>       return true;
>     }
>     if (!(next[a] < t1)) break;
>     t = next[a];
>     next[a] += delta[a];
>     cell[a] += step[a];
>     if (cell[a] < 0 || cell[a] >= count[a]) break;
>   }
>   return in_run;
> }
>
> enum class Mode : std::uint8_t {
>   March,    // ask at t, and move on by what the field says is free
>   Ahead1,   // next to the surface: is the ray inside half a tolerance further on?
>   Ahead2,   // ... or a whole tolerance further on?
>   Close,    // outside at lo, inside at hi: halve
>   Final,    // ask once more at the place of the hit, with the gradient
>   SpanOut,  // the equations gave the entry: just before it the ray must be outside
>   SpanIn,   // ... and just behind it inside
>   CutIn,    // the ray enters the kept side of the cut here: is it in the material?
>   Done,
> };
>
> struct Walker {
>   std::uint32_t pixel = 0;
>   Ray ray;
>   Mode mode = Mode::March;
>   double start = 0.0;     // where the ray enters its first full cell
>   double t = 0.0;         // where the field is asked next
>   double leave = 0.0;     // the end of the run of full cells it is in
>   double outside = -1.0;  // the last place that was certainly outside. Below 0: none yet
>   double lo = 0.0;
>   double hi = 0.0;
>   bool lo_outside = false;
>   double entry = 0.0;  // SpanOut, SpanIn: what the equations gave
>   eval::Sample kept;   // SpanOut: the answer just before the entry
>   std::uint32_t steps = 0;
>   bool from_spans = false;
>   double from = 0.0;  // where the ray enters the side of the cut that is kept
>   double to = kInf;   // ... and where it leaves it
> };
>
> bool no_bound(const eval::Sample& s) {
>   return s.status == eval::Status::Unknown && !std::isfinite(s.error_bound);
> }
> bool inside(const eval::Sample& s) { return s.value < -s.error_bound; }
> bool outside(const eval::Sample& s) { return s.value > s.error_bound; }
>
> }  // namespace
>
> const char* to_string(Hit h) noexcept {
>   switch (h) {
>     case Hit::None:
>       return "none";
>     case Hit::Certified:
>       return "certified";
>     case Hit::NotProven:
>       return "not proven";
>     case Hit::Open:
>       return "open";
>     case Hit::Cut:
>       return "cut";
>   }
>   return "?";
> }
>
> Occupancy occupancy(const SurfaceCells& cells, std::uint32_t most_a_side) {
>   Occupancy o;
>   if (cells.cells.empty() || !(cells.size > 0.0)) return o;
>   Cell lo = cells.cells.front();
>   Cell hi = lo;
>   for (const Cell& c : cells.cells) {
>     lo = {std::min(lo.i, c.i), std::min(lo.j, c.j), std::min(lo.k, c.k)};
>     hi = {std::max(hi.i, c.i), std::max(hi.j, c.j), std::max(hi.k, c.k)};
>   }
>   const std::int64_t longest =
>       std::max({std::int64_t{hi.i} - lo.i, std::int64_t{hi.j} - lo.j, std::int64_t{hi.k} - lo.k}) +
>       1;
>   std::int32_t by = 1;
>   while (longest / by > static_cast<std::int64_t>(std::max<std::uint32_t>(1, most_a_side)) &&
>          by < (1 << 28)) {
>     by *= 2;
>   }
>   o.side = cells.size * by;
>   o.first = {floor_div(lo.i, by), floor_div(lo.j, by), floor_div(lo.k, by)};
>   o.nx = static_cast<std::uint32_t>(floor_div(hi.i, by) - o.first.i + 1);
>   o.ny = static_cast<std::uint32_t>(floor_div(hi.j, by) - o.first.j + 1);
>   o.nz = static_cast<std::uint32_t>(floor_div(hi.k, by) - o.first.k + 1);
>   o.full.assign(std::size_t{o.nx} * o.ny * o.nz, 0);
>   for (std::size_t n = 0; n < cells.cells.size(); ++n) {
>     const Cell& c = cells.cells[n];
>     const std::size_t a = static_cast<std::size_t>(floor_div(c.i, by) - o.first.i);
>     const std::size_t b = static_cast<std::size_t>(floor_div(c.j, by) - o.first.j);
>     const std::size_t d = static_cast<std::size_t>(floor_div(c.k, by) - o.first.k);
>     std::uint8_t& cell = o.full[(d * o.ny + b) * o.nx + a];
>     if (cell == 0) ++o.cells;
>     cell = 1;
>     o.any_open = o.any_open || cells.open[n] != 0;
>   }
>   return o;
> }
>
> bool has_spans(const compile::Program& program) { return spans::possible(program); }
>
> DirectView direct_view(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const Occupancy& occupancy, const Camera& camera,
>                        const DirectOptions& options, JobContext& job) {
>   DirectView out;
>   if (!valid(camera)) {
>     out.note = "the camera describes no picture";
>     return out;
>   }
>   double tolerance = options.tolerance;
>   if (!(tolerance > 0.0) || !std::isfinite(tolerance)) {
>     const Box3& b = program.bounds;
>     tolerance = b.is_finite() ? norm(b.hi - b.lo) / 4000.0 : 0.0;
>   }
>   if (!(tolerance > 0.0)) {
>     out.note = "the shape has no size";
>     return out;
>   }
>   const std::size_t pixels = std::size_t{camera.width} * camera.rows;
>   out.width = camera.width;
>   out.rows = camera.rows;
>   out.tolerance = tolerance;
>   out.hit.assign(pixels, Hit::None);
>   out.t.assign(pixels, 0.0);
>   out.within.assign(pixels, 0.0);
>   out.normal.assign(pixels, Vec3{});
>   out.patch.assign(pixels, kNoPatch);
>   out.spans_used = options.spans && spans::possible(program);
>
>   const double near = tolerance / 64.0;
>   const double fine = tolerance / 4.0;
>   const double beside = tolerance / 8.0;
>   std::map<eval::PatchId, std::uint32_t> numbers;
>   const auto number_of = [&](const eval::PatchId& patch) {
>     const auto [it, added] = numbers.emplace(patch, static_cast<std::uint32_t>(out.patches.size()));
>     if (added) out.patches.push_back(patch);
>     return it->second;
>   };
>   const auto finish = [&](Walker& w, Hit hit, double t, double within, const eval::Sample* s) {
>     if ((hit == Hit::Certified || hit == Hit::NotProven) && t > w.to) {
>       w.mode = Mode::Done;  // the surface is met on the side that is taken away
>       return;
>     }
>     out.hit[w.pixel] = hit;
>     out.t[w.pixel] = t;
>     out.within[w.pixel] = within;
>     if (s != nullptr) {
>       out.normal[w.pixel] = s->gradient;
>       if (!s->patch.none()) out.patch[w.pixel] = number_of(s->patch);
>     }
>     if (hit == Hit::Certified || hit == Hit::NotProven) {
>       ++(w.from_spans ? out.by_spans : out.by_steps);
>     }
>     w.mode = Mode::Done;
>   };
>
>   std::vector<Walker> walkers;
>   walkers.reserve(pixels);
>   spans::Tape tape;
>   if (out.spans_used) tape = spans::prepare(program);
>   // Sets a ray on its way from `w.from`. False: nothing is on its way. `fresh`: the field was not
>   // asked about the ray yet.
>   const auto begin = [&](Walker& w, bool fresh) {
>     double enter = 0.0;
>     if (!next_run(occupancy, w.ray, w.from, enter, w.leave) || enter > w.to) {
>       if (fresh) ++out.skipped;
>       return false;
>     }
>     w.mode = Mode::March;
>     w.outside = -1.0;
>     w.from_spans = false;
>     w.start = enter;
>     w.t = enter;
>     if (out.spans_used) {
>       const spans::Answer by_equations = spans::follow(tape, w.ray, enter, 4.0 * tolerance);
>       if (by_equations.kind == spans::Kind::Miss) {
>         ++out.cleared;  // the ray meets nothing, and that is no close call
>         return false;
>       }
>       // The entry, when it is no close call and lies behind the start. The field confirms it.
>       if (by_equations.kind == spans::Kind::Entry && by_equations.t - beside > enter) {
>         if (by_equations.t > w.to) return false;  // on the side that is taken away
>         w.mode = Mode::SpanOut;
>         w.entry = by_equations.t;
>         w.from_spans = true;
>         w.lo = w.entry - beside;
>         w.hi = w.entry + beside;
>       }
>     }
>     return true;
>   };
>   for (std::uint32_t row = 0; row < camera.rows; ++row) {
>     if (job.cancelled()) return DirectView{};
>     for (std::uint32_t column = 0; column < camera.width; ++column) {
>       Walker w;
>       w.pixel = row * camera.width + column;
>       w.ray = ray(camera, column + 0.5, row + 0.5);
>       if (options.cut) {
>         // Kept: the places t of the ray with slope * t <= room.
>         const double slope = dot(options.cut->normal, w.ray.way);
>         const double room = options.cut->offset - dot(options.cut->normal, w.ray.origin);
>         if (slope > 0.0) {
>           w.to = room / slope;
>         } else if (slope < 0.0) {
>           w.from = std::max(0.0, room / slope);
>         }
>         if (w.to < 0.0 || (slope == 0.0 && room < 0.0)) {
>           ++out.away;
>           continue;
>         }
>       }
>       if (w.from > 0.0) {
>         // The ray comes through what is taken away. Where it enters the kept side the field says
>         // whether that is in the material.
>         w.mode = Mode::CutIn;
>         w.t = w.from;
>         walkers.push_back(w);
>         continue;
>       }
>       if (begin(w, true)) walkers.push_back(w);
>     }
>   }
>
>   eval::EvalOptions plain;
>   plain.gradient = false;
>   plain.within_mm = options.within_mm;
>   eval::EvalOptions sloped = plain;
>   sloped.gradient = true;
>   const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
>   std::vector<std::size_t> active(walkers.size());
>   for (std::size_t n = 0; n < active.size(); ++n) active[n] = n;
>   std::vector<Vec3> points;
>   std::vector<eval::Sample> samples;
>   std::vector<std::size_t> order;
>   const auto place = [](const Walker& w) {
>     switch (w.mode) {
>       case Mode::Ahead1:
>       case Mode::Ahead2:
>       case Mode::SpanIn:
>         return w.hi;
>       case Mode::Close:
>         return 0.5 * (w.lo + w.hi);
>       case Mode::Final:
>       case Mode::SpanOut:
>         return w.lo;
>       default:
>         return w.t;
>     }
>   };
>   const auto with_slope = [](const Walker& w) {
>     return w.mode == Mode::Final || w.mode == Mode::SpanOut;
>   };
>   const auto to_march = [&](Walker& w) {
>     w.mode = Mode::March;
>     w.t = w.start;
>     w.outside = -1.0;
>     w.from_spans = false;
>   };
>   while (!active.empty()) {
>     if (job.cancelled()) return DirectView{};
>     ++out.rounds;
>     // Those that need the gradient first, so that each kind is asked in one go.
>     order.clear();
>     for (std::size_t n : active) {
>       if (with_slope(walkers[n])) order.push_back(n);
>     }
>     const std::size_t sloped_count = order.size();
>     for (std::size_t n : active) {
>       if (!with_slope(walkers[n])) order.push_back(n);
>     }
>     points.resize(order.size());
>     samples.resize(order.size());
>     for (std::size_t k = 0; k < order.size(); ++k) {
>       const Walker& w = walkers[order[k]];
>       points[k] = w.ray.origin + place(w) * w.ray.way;
>     }
>     const auto ask = [&](std::size_t from, std::size_t count, const eval::EvalOptions& how) {
>       for (std::size_t at = 0; at < count; at += batch) {
>         const std::size_t some = std::min(batch, count - at);
>         evaluator.eval(std::span<const Vec3>(points).subspan(from + at, some), how,
>                        std::span<eval::Sample>(samples).subspan(from + at, some));
>       }
>     };
>     ask(0, sloped_count, sloped);
>     ask(sloped_count, order.size() - sloped_count, plain);
>     out.asked += order.size();
>
>     for (std::size_t k = 0; k < order.size(); ++k) {
>       Walker& w = walkers[order[k]];
>       const eval::Sample& s = samples[k];
>       ++w.steps;
>       switch (w.mode) {
>         case Mode::CutIn:
>           if (no_bound(s)) {
>             finish(w, Hit::Open, w.from, kInf, nullptr);
>           } else if (inside(s)) {
>             finish(w, Hit::Cut, w.from, 0.0, nullptr);
>             out.normal[w.pixel] = options.cut->normal;
>             ++out.on_cut;
>           } else if (!begin(w, false)) {
>             w.mode = Mode::Done;
>           }
>           break;
>         case Mode::SpanOut:
>           if (outside(s)) {
>             w.kept = s;
>             w.mode = Mode::SpanIn;
>           } else {
>             to_march(w);
>           }
>           break;
>         case Mode::SpanIn:
>           if (inside(s)) {
>             finish(w, Hit::Certified, w.entry, w.hi - w.lo, &w.kept);
>           } else {
>             to_march(w);
>           }
>           break;
>         case Mode::March: {
>           if (no_bound(s)) {
>             finish(w, Hit::Open, w.t, kInf, nullptr);
>             break;
>           }
>           if (inside(s)) {
>             if (w.outside < 0.0) {
>               // The ray starts in the material: the picture shows the place it starts at.
>               w.lo = w.t;
>               w.hi = w.t;
>               w.lo_outside = false;
>               w.mode = Mode::Final;
>             } else {
>               w.lo = w.outside;
>               w.hi = w.t;
>               w.lo_outside = true;
>               w.mode = w.hi - w.lo <= fine ? Mode::Final : Mode::Close;
>             }
>             break;
>           }
>           const double free = std::abs(s.value) - s.error_bound;
>           if (outside(s) && free > near) {
>             w.outside = w.t;
>             w.t += free;
>             if (w.t > w.leave) {
>               double enter = 0.0;
>               if (!next_run(occupancy, w.ray, w.t, enter, w.leave)) {
>                 w.mode = Mode::Done;  // nothing more on its way
>                 break;
>               }
>               w.t = std::max(w.t, enter);
>             }
>             if (w.t > w.to) w.mode = Mode::Done;  // the rest runs through what is taken away
>             break;
>           }
>           // Next to the surface. Is the ray inside a little further on?
>           w.lo = w.t;
>           w.lo_outside = outside(s);
>           w.hi = w.t + 0.5 * tolerance;
>           w.mode = Mode::Ahead1;
>           break;
>         }
>         case Mode::Ahead1:
>           if (inside(s)) {
>             w.mode = Mode::Close;
>           } else {
>             w.hi = w.lo + tolerance;
>             w.mode = Mode::Ahead2;
>           }
>           break;
>         case Mode::Ahead2:
>           if (inside(s)) {
>             w.mode = Mode::Close;
>           } else {
>             // Zero cannot be excluded at lo, and the ray is not inside within a tolerance. Ask
>             // there once more: what is shown is the place, labelled as not proven.
>             w.hi = w.lo;
>             w.lo_outside = false;
>             w.mode = Mode::Final;
>           }
>           break;
>         case Mode::Close:
>           if (inside(s)) {
>             w.hi = 0.5 * (w.lo + w.hi);
>           } else if (outside(s)) {
>             w.lo = 0.5 * (w.lo + w.hi);
>             w.lo_outside = true;
>           } else {
>             // The middle is on the surface as far as the field can tell.
>             w.lo = 0.5 * (w.lo + w.hi);
>             w.hi = w.lo;
>             w.lo_outside = false;
>             w.mode = Mode::Final;
>             break;
>           }
>           if (w.hi - w.lo <= fine) w.mode = Mode::Final;
>           break;
>         case Mode::Final: {
>           const bool crossing = w.lo_outside && w.hi > w.lo;  // outside at lo, inside at hi
>           const bool on_it =
>               s.status == eval::Status::Certified && std::abs(s.value) + s.error_bound <= tolerance;
>           const bool in_it = w.hi == w.lo && !w.lo_outside && inside(s);  // started inside
>           if (crossing) {
>             finish(w, Hit::Certified, w.lo, w.hi - w.lo, &s);
>           } else if (on_it) {
>             finish(w, Hit::Certified, w.lo, std::abs(s.value) + s.error_bound, &s);
>           } else if (in_it) {
>             finish(w, Hit::Certified, w.lo, 0.0, &s);
>           } else {
>             finish(w, Hit::NotProven, w.lo, kInf, &s);
>           }
>           break;
>         }
>         case Mode::Done:
>           break;
>       }
>       if (w.mode != Mode::Done && w.steps >= options.most_steps) {
>         finish(w, Hit::Open, place(w), kInf, nullptr);
>       }
>     }
>     std::size_t left = 0;
>     for (std::size_t n : active) {
>       if (walkers[n].mode != Mode::Done) active[left++] = n;
>     }
>     active.resize(left);
>     job.report("following the rays",
>                1.0 - static_cast<double>(left) / static_cast<double>(walkers.size() + 1));
>   }
>   return out;
> }
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[Mode_1]] - `contains` [EXTRACTED]
- [[Walker]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[direct_view()]] - `contains` [EXTRACTED]
- [[floor_div()]] - `contains` [EXTRACTED]
- [[has_spans()]] - `contains` [EXTRACTED]
- [[inside()_2]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[next_run()]] - `contains` [EXTRACTED]
- [[no_bound()]] - `contains` [EXTRACTED]
- [[occupancy()]] - `contains` [EXTRACTED]
- [[outside()_1]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[spans.h]] - `imports` [EXTRACTED]
- [[to_string()_1]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225