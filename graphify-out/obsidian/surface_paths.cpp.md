---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# surface_paths.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/surface_paths.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp) · 723 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The three ways to a picture side by side (docs/specs/PHASE_1_5.md, step #8, marks 101 and
// 102): the triangles, the direct view (plan A) and the kept points (plan B). One engine is asked
// for the same parts, cameras, edits and tolerance, and every picture is judged pixel by pixel
// against rays that the reference follows. No path has to win, and none is left out.
//
//   fg_surface_paths [--threads n] [--no-gpu] [--rows n] [--no-plate] [--spring <file>]
//
// Always: a plate whose hole is dragged across its edge. With --spring: a file with freeform
// faces, seen from the side and at two grazing angles. The file is never named in the output.
//
// What a pixel is counted as, where the reference's ray is certain:
//   open     the ray meets the part, and the path shows nothing there (material drawn open)
//   closed   the ray meets nothing, and the path shows the part there (a gap drawn closed)
//   astray   the shown point is farther from the surface than the path states
//   through  the shown point lies behind the first wall: the ray left that wall on the way
// A turn of the camera costs the triangles and the points no request to the engine: the page
// draws what it holds again. Only the direct view asks the engine for a new picture.
```

> [!abstract]- Full source (723 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The three ways to a picture side by side (docs/specs/PHASE_1_5.md, step #8, marks 101 and
> // 102): the triangles, the direct view (plan A) and the kept points (plan B). One engine is asked
> // for the same parts, cameras, edits and tolerance, and every picture is judged pixel by pixel
> // against rays that the reference follows. No path has to win, and none is left out.
> //
> //   fg_surface_paths [--threads n] [--no-gpu] [--rows n] [--no-plate] [--spring <file>]
> //
> // Always: a plate whose hole is dragged across its edge. With --spring: a file with freeform
> // faces, seen from the side and at two grazing angles. The file is never named in the output.
> //
> // What a pixel is counted as, where the reference's ray is certain:
> //   open     the ray meets the part, and the path shows nothing there (material drawn open)
> //   closed   the ray meets nothing, and the path shows the part there (a gap drawn closed)
> //   astray   the shown point is farther from the surface than the path states
> //   through  the shown point lies behind the first wall: the ray left that wall on the way
> // A turn of the camera costs the triangles and the points no request to the engine: the page
> // draws what it holds again. Only the direct view asks the engine for a new picture.
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdint>
> #include <cstdio>
> #include <cstdlib>
> #include <memory>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/view/camera.h"
> #include "fieldgeom/view/direct.h"
> #include "fieldgeom/view/witness.h"
>
> namespace {
>
> using fg::Vec3;
> namespace api = fg::api;
> namespace view = fg::view;
> using Clock = std::chrono::steady_clock;
>
> // How far the GPU may be from the float64 reference in an answer, mm: as the service asks
> // (apps/service/service.cpp).
> constexpr double kAllowance = 0.001;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> // What a path shows, pixel by pixel.
> enum : std::uint8_t { kNothing = 0, kShown = 1, kNotProven = 2, kNoClaim = 3 };
> struct Picture {
>   std::vector<std::uint8_t> label;
>   std::vector<double> t;       // how far along the pixel's ray
>   std::vector<double> stated;  // the surface is said to be no farther from the shown point
>   explicit Picture(std::size_t pixels)
>       : label(pixels, kNothing), t(pixels, 0.0), stated(pixels, 0.0) {}
> };
>
> // The pixels of an orthographic camera as a plane.
> struct Plane {
>   Vec3 origin;  // the middle of pixel (0, 0)
>   Vec3 across;  // one pixel to the right, mm
>   Vec3 down;    // one pixel down, mm
>   Vec3 way;
>   double pixel = 0.0;  // the side of a pixel, mm
> };
> Plane plane_of(const view::Camera& c) {
>   const view::Ray a = view::ray(c, 0.5, 0.5);
>   const view::Ray b = view::ray(c, 1.5, 0.5);
>   const view::Ray d = view::ray(c, 0.5, 1.5);
>   return {a.origin, b.origin - a.origin, d.origin - a.origin, a.way, norm(b.origin - a.origin)};
> }
> struct Seen {
>   double column = 0.0;  // in pixels from the middle of pixel (0, 0)
>   double row = 0.0;
>   double t = 0.0;
> };
> Seen seen(const Plane& pl, const Vec3& p) {
>   const Vec3 rel = p - pl.origin;
>   const double pp = pl.pixel * pl.pixel;
>   return {dot(rel, pl.across) / pp, dot(rel, pl.down) / pp, dot(rel, pl.way)};
> }
>
> // The triangles as the page draws them: the nearest one under the middle of each pixel.
> Picture drawn(const fg::mesh::Surface& s, const view::Camera& c) {
>   const Plane pl = plane_of(c);
>   Picture out(std::size_t{c.width} * c.rows);
>   const double stated = std::max(s.tolerance, s.farthest);
>   for (std::size_t k = 0; k + 2 < s.triangles.size(); k += 3) {
>     const Seen a = seen(pl, s.points[s.triangles[k]]);
>     const Seen b = seen(pl, s.points[s.triangles[k + 1]]);
>     const Seen d = seen(pl, s.points[s.triangles[k + 2]]);
>     const double area =
>         (b.column - a.column) * (d.row - a.row) - (b.row - a.row) * (d.column - a.column);
>     if (std::abs(area) < 1e-12) continue;
>     const double lo_i = std::ceil(std::min({a.column, b.column, d.column}));
>     const double hi_i = std::floor(std::max({a.column, b.column, d.column}));
>     const double lo_j = std::ceil(std::min({a.row, b.row, d.row}));
>     const double hi_j = std::floor(std::max({a.row, b.row, d.row}));
>     const long i0 = std::max(0L, static_cast<long>(lo_i));
>     const long i1 = std::min(static_cast<long>(c.width) - 1, static_cast<long>(hi_i));
>     const long j0 = std::max(0L, static_cast<long>(lo_j));
>     const long j1 = std::min(static_cast<long>(c.rows) - 1, static_cast<long>(hi_j));
>     for (long j = j0; j <= j1; ++j) {
>       for (long i = i0; i <= i1; ++i) {
>         const double x = static_cast<double>(i);
>         const double y = static_cast<double>(j);
>         const double wa = ((b.column - x) * (d.row - y) - (b.row - y) * (d.column - x)) / area;
>         const double wb = ((d.column - x) * (a.row - y) - (d.row - y) * (a.column - x)) / area;
>         const double wd = 1.0 - wa - wb;
>         if (wa < -1e-9 || wb < -1e-9 || wd < -1e-9) continue;
>         const double t = wa * a.t + wb * b.t + wd * d.t;
>         const std::size_t n = static_cast<std::size_t>(j) * c.width + static_cast<std::size_t>(i);
>         if (out.label[n] == kNothing || t < out.t[n]) {
>           out.label[n] = kShown;
>           out.t[n] = t;
>           out.stated[n] = stated;
>         }
>       }
>     }
>   }
>   return out;
> }
>
> // The points as the page draws them (apps/web/src/viewport.ts): each by its piece
> // (view::on_piece), the flat disc of its footprint that lies in the surface, cut at its ends. A
> // pixel shows the nearest piece that the line through its middle meets. `round_dots`: as they
> // were drawn before the pieces, each a round dot that faces the eye, 1.6 footprints across and
> // never under two pixels.
> Picture drawn(const view::WitnessCache& cache, const view::Camera& c, bool round_dots = false) {
>   const Plane pl = plane_of(c);
>   Picture out(std::size_t{c.width} * c.rows);
>   for (const view::Witness& w : cache.points) {
>     const Seen at = seen(pl, w.point);
>     const double radius =
>         round_dots ? std::max(1.0, 0.8 * w.footprint / pl.pixel) : w.footprint / pl.pixel;
>     const double facing = dot(w.normal, pl.way);
>     if (!round_dots && std::abs(facing) < 1e-9) continue;  // seen from its edge
>     const long i0 = std::max(0L, static_cast<long>(std::ceil(at.column - radius)));
>     const long i1 =
>         std::min(static_cast<long>(c.width) - 1, static_cast<long>(std::floor(at.column + radius)));
>     const long j0 = std::max(0L, static_cast<long>(std::ceil(at.row - radius)));
>     const long j1 =
>         std::min(static_cast<long>(c.rows) - 1, static_cast<long>(std::floor(at.row + radius)));
>     for (long j = j0; j <= j1; ++j) {
>       for (long i = i0; i <= i1; ++i) {
>         double t = at.t;
>         if (round_dots) {
>           const double dx = static_cast<double>(i) - at.column;
>           const double dy = static_cast<double>(j) - at.row;
>           if (dx * dx + dy * dy > radius * radius) continue;
>         } else {
>           // Where the line through the middle of the pixel meets the plane of the disc.
>           const Vec3 from =
>               pl.origin + static_cast<double>(i) * pl.across + static_cast<double>(j) * pl.down;
>           t = dot(w.point - from, w.normal) / facing;
>           if (!view::on_piece(w, from + t * pl.way)) continue;
>         }
>         const std::size_t n = static_cast<std::size_t>(j) * c.width + static_cast<std::size_t>(i);
>         if (out.label[n] != kNothing && t >= out.t[n]) continue;
>         out.label[n] = w.status == fg::eval::Status::Certified ? kShown : kNotProven;
>         out.t[n] = t;
>         out.stated[n] = (round_dots ? radius * pl.pixel : w.footprint) + w.bound;
>       }
>     }
>   }
>   return out;
> }
>
> Picture drawn(const view::DirectView& v) {
>   Picture out(v.hit.size());
>   for (std::size_t n = 0; n < v.hit.size(); ++n) {
>     switch (v.hit[n]) {
>       case view::Hit::None:
>         out.label[n] = kNothing;
>         break;
>       case view::Hit::Certified:
>         out.label[n] = kShown;
>         break;
>       case view::Hit::NotProven:
>         out.label[n] = kNotProven;
>         break;
>       case view::Hit::Open:
>         out.label[n] = kNoClaim;
>         break;
>       case view::Hit::Cut:
>         out.label[n] = kShown;
>         break;
>     }
>     out.t[n] = v.t[n];
>     out.stated[n] = v.within[n];
>   }
>   return out;
> }
>
> struct Tally {
>   std::uint64_t pixels = 0;
>   std::uint64_t judged = 0;  // the reference's ray is certain
>   std::uint64_t meets = 0;   // of them: it meets the part
>   std::uint64_t open = 0;
>   std::uint64_t closed = 0;
>   std::uint64_t astray = 0;
>   std::uint64_t through = 0;
>   // By the path's own label.
>   std::uint64_t shown = 0;
>   std::uint64_t shown_wrong = 0;  // shown as certain, and closed, astray or through
>   std::uint64_t not_proven = 0;
>   std::uint64_t no_claim = 0;
>   Tally& operator+=(const Tally& o) {
>     pixels += o.pixels;
>     judged += o.judged;
>     meets += o.meets;
>     open += o.open;
>     closed += o.closed;
>     astray += o.astray;
>     through += o.through;
>     shown += o.shown;
>     shown_wrong += o.shown_wrong;
>     not_proven += o.not_proven;
>     no_claim += o.no_claim;
>     return *this;
>   }
> };
>
> double least(const fg::Interval& d) { return d.lo() > 0.0 ? d.lo() : d.hi() < 0.0 ? -d.hi() : 0.0; }
>
> // The reference's rays of one camera: followed once, used for every path.
> std::vector<fg::query::RayHit> truth_of(const fg::compile::Program& program, const view::Camera& c,
>                                         unsigned threads) {
>   std::vector<fg::query::RayHit> out(std::size_t{c.width} * c.rows);
>   const double reach = 4.0 * norm(program.bounds.hi - program.bounds.lo) + norm(c.eye - c.target);
>   std::vector<std::thread> crew;
>   for (unsigned k = 0; k < threads; ++k) {
>     crew.emplace_back([&, k] {
>       for (std::uint32_t row = k; row < c.rows; row += threads) {
>         for (std::uint32_t column = 0; column < c.width; ++column) {
>           const view::Ray r = view::ray(c, column + 0.5, row + 0.5);
>           out[std::size_t{row} * c.width + column] =
>               fg::query::ray_cast(program, r.origin, r.way, reach);
>         }
>       }
>     });
>   }
>   for (std::thread& t : crew) t.join();
>   return out;
> }
>
> Tally judged(const fg::compile::Program& program, const view::Camera& c,
>              const std::vector<fg::query::RayHit>& truth, const Picture& p, unsigned threads) {
>   std::vector<Tally> parts(threads);
>   std::vector<std::thread> crew;
>   for (unsigned k = 0; k < threads; ++k) {
>     crew.emplace_back([&, k] {
>       Tally& tally = parts[k];
>       for (std::uint32_t row = k; row < c.rows; row += threads) {
>         for (std::uint32_t column = 0; column < c.width; ++column) {
>           const std::size_t n = std::size_t{row} * c.width + column;
>           const fg::query::RayHit& ray = truth[n];
>           const std::uint8_t label = p.label[n];
>           ++tally.pixels;
>           tally.shown += label == kShown;
>           tally.not_proven += label == kNotProven;
>           tally.no_claim += label == kNoClaim;
>           if (!ray.certain) continue;
>           ++tally.judged;
>           tally.meets += ray.hit;
>           const bool drawn = label == kShown || label == kNotProven;
>           bool wrong = false;
>           if (ray.hit && label == kNothing) ++tally.open;
>           if (!ray.hit && drawn) {
>             ++tally.closed;
>             wrong = true;
>           }
>           if (drawn) {
>             const view::Ray r = view::ray(c, column + 0.5, row + 0.5);
>             const double stated = p.stated[n];
>             const Vec3 at = r.origin + p.t[n] * r.way;
>             if (least(fg::eval::evaluate(program, at).distance) > stated + 1e-9) {
>               ++tally.astray;
>               wrong = true;
>             }
>             // Behind the first wall: somewhere between the reference's hit and the shown point
>             // the ray is farther from the surface than the path may be.
>             if (ray.hit && !ray.started_inside && p.t[n] > ray.t + ray.within + stated) {
>               bool left = false;
>               for (int step = 1; step <= 8 && !left; ++step) {
>                 const double t = ray.t + (p.t[n] - ray.t) * step / 9.0;
>                 left = least(fg::eval::evaluate(program, r.origin + t * r.way).distance) >
>                        stated + ray.within + 1e-9;
>               }
>               if (left) {
>                 ++tally.through;
>                 wrong = true;
>               }
>             }
>           }
>           tally.shown_wrong += wrong && label == kShown;
>         }
>       }
>     });
>   }
>   for (std::thread& t : crew) t.join();
>   Tally all;
>   for (const Tally& t : parts) all += t;
>   return all;
> }
>
> void print(const char* path, const Tally& t) {
>   std::printf(
>       "    %-9s open %llu, closed %llu, astray %llu, through %llu | shown as certain %llu "
>       "(wrong %llu), not proven %llu, nothing claimed %llu\n",
>       path, static_cast<unsigned long long>(t.open), static_cast<unsigned long long>(t.closed),
>       static_cast<unsigned long long>(t.astray), static_cast<unsigned long long>(t.through),
>       static_cast<unsigned long long>(t.shown), static_cast<unsigned long long>(t.shown_wrong),
>       static_cast<unsigned long long>(t.not_proven), static_cast<unsigned long long>(t.no_claim));
> }
>
> double megabytes(std::uint64_t bytes) { return static_cast<double>(bytes) / (1024.0 * 1024.0); }
>
> // The bytes a path's result takes on the page's side.
> std::uint64_t bytes_of(const fg::mesh::Surface& s) {
>   return s.points.size() * 12 + s.normals.size() * 12 + s.patch.size() * 4 + s.triangles.size() * 4;
> }
> std::uint64_t bytes_of(const view::DirectView& v) {
>   // Label, depth, bound and normal of every pixel, and the number of its face.
>   return v.hit.size() * (1 + 4 + 4 + 12 + 4);
> }
> std::uint64_t bytes_of(const view::WitnessCache& w) {
>   // Point, normal, 64-bit record, bound, footprint, status and the two ends of every point.
>   return w.points.size() * (12 + 12 + 8 + 4 + 4 + 1 + 16);
> }
>
> struct Bench {
>   std::unique_ptr<api::Engine> engine;
>   unsigned threads = 1;
>   std::uint32_t rows = 120;
>   bool with_plate = true;
>   bool failed = false;
>
>   view::Camera camera(const fg::Box3& box, const Vec3& from) const {
>     const Vec3 centre = 0.5 * (box.lo + box.hi);
>     const double reach = norm(box.hi - box.lo);
>     view::Camera c;
>     c.target = centre;
>     c.eye = centre + (1.5 * reach / norm(from)) * from;
>     c.height = 1.05 * reach;
>     if (std::abs(from.x) < 1e-9 && std::abs(from.y) < 1e-9) c.up = {0.0, 1.0, 0.0};
>     c.rows = rows;
>     c.width = rows * 4 / 3;
>     return c;
>   }
>
>   struct Mesh {
>     std::unique_ptr<api::SurfaceJob> job;
>     double seconds = 0.0;
>   };
>   Mesh mesh(const std::shared_ptr<const api::Scene>& scene, double tolerance) {
>     fg::mesh::SurfaceOptions options;
>     options.tolerance = tolerance;
>     const Clock::time_point start = Clock::now();
>     Mesh out;
>     out.job = engine->surface(scene, options);
>     failed |= out.job->wait() != api::JobState::Succeeded;
>     out.seconds = since(start);
>     return out;
>   }
>   struct Direct {
>     std::unique_ptr<api::DirectJob> job;
>     double seconds = 0.0;
>   };
>   Direct direct(const std::shared_ptr<const api::Scene>& scene, const view::Camera& c,
>                 double tolerance, std::shared_ptr<const view::Occupancy> occupancy) {
>     api::DirectRequest asked;
>     asked.camera = c;
>     asked.options.tolerance = tolerance;
>     asked.options.within_mm = kAllowance;
>     asked.occupancy = std::move(occupancy);
>     const Clock::time_point start = Clock::now();
>     Direct out;
>     out.job = engine->view_direct(scene, std::move(asked));
>     failed |= out.job->wait() != api::JobState::Succeeded;
>     out.seconds = since(start);
>     return out;
>   }
>   struct Points {
>     std::unique_ptr<api::WitnessJob> job;
>     double seconds = 0.0;
>   };
>   Points points(const std::shared_ptr<const api::Scene>& scene, double spacing,
>                 std::shared_ptr<const view::WitnessCache> from,
>                 std::shared_ptr<const api::Scene> before) {
>     api::WitnessRequest asked;
>     asked.options.spacing = spacing;
>     asked.options.within_mm = kAllowance;
>     asked.from = std::move(from);
>     asked.before = std::move(before);
>     const Clock::time_point start = Clock::now();
>     Points out;
>     out.job = engine->witnesses(scene, std::move(asked));
>     failed |= out.job->wait() != api::JobState::Succeeded || out.job->cache() == nullptr;
>     out.seconds = since(start);
>     return out;
>   }
>
>   // One camera on one scene: the three pictures against the same rays.
>   void compare(const api::Scene& scene, const view::Camera& c, const fg::mesh::Surface& surface,
>                const view::DirectView& picture, const view::WitnessCache& cache) {
>     const Clock::time_point start = Clock::now();
>     const std::vector<fg::query::RayHit> truth = truth_of(*scene.program, c, threads);
>     std::printf("    the reference followed its rays in %.1f s\n", since(start));
>     std::fflush(stdout);
>     std::uint64_t certain = 0;
>     std::uint64_t meets = 0;
>     for (const fg::query::RayHit& r : truth) {
>       certain += r.certain;
>       meets += r.certain && r.hit;
>     }
>     std::printf(
>         "    %u x %u pixels of %.4f mm, the reference is certain at %llu, %llu meet the part\n",
>         c.width, c.rows, plane_of(c).pixel, static_cast<unsigned long long>(certain),
>         static_cast<unsigned long long>(meets));
>     print("mesh", judged(*scene.program, c, truth, drawn(surface, c), threads));
>     print("direct", judged(*scene.program, c, truth, drawn(picture), threads));
>     print("points", judged(*scene.program, c, truth, drawn(cache, c), threads));
>     // As the points were drawn before their pieces, for the comparison of mark 143.
>     print("round dots", judged(*scene.program, c, truth, drawn(cache, c, true), threads));
>     std::fflush(stdout);
>   }
>
>   void memory(const char* when) const {
>     const api::MemoryUse m = engine->memory();
>     std::printf("  GPU memory %s: %.1f MB of %.1f MB allowed (%s)\n", when, megabytes(m.used),
>                 megabytes(m.allowed), m.from.c_str());
>   }
> };
>
> // A plate of 60 x 40 x 6 with a hole of 10 through it, its axis at (hole_x, 0): the plate of
> // mark 100, as a design with one parameter.
> const char* const kPlate = R"({
>   "schema_version": 1,
>   "units": "mm",
>   "root": 4,
>   "params": [{"id": 1, "name": "hole_x", "value": 14}],
>   "nodes": [
>     {"id": 1, "kind": "box", "name": "plate", "args": [60, 40, 6]},
>     {"id": 2, "kind": "cylinder", "name": "hole", "args": [10, 20]},
>     {"id": 3, "kind": "transform", "inputs": [2], "args": [{"param": 1}, 0, 0]},
>     {"id": 4, "kind": "difference", "name": "plate with hole", "inputs": [1, 3]}
>   ]
> })";
>
> void gpu_line(const char* path, const api::GpuUse& g) {
>   if (g.used) {
>     std::printf(
>         "    %-9s GPU %s: %llu points asked, %llu left to the processor, %.1f MB of bricks\n", path,
>         g.device.c_str(), static_cast<unsigned long long>(g.points),
>         static_cast<unsigned long long>(g.left), megabytes(g.memory));
>   } else {
>     std::printf("    %-9s processor (%s)\n", path, g.why.empty() ? "no GPU asked" : g.why.c_str());
>   }
> }
>
> void plate(Bench& b) {
>   std::printf("PLATE: a hole of 10 mm dragged across the edge of a plate of 60 x 40 x 6\n");
>   std::shared_ptr<const api::Scene> first =
>       api::shape_scene(kPlate, "plate", fg::null_job_context(), b.threads);
>   if (first == nullptr || first->program == nullptr) {
>     std::printf("  the plate could not be built\n");
>     b.failed = true;
>     return;
>   }
>   const std::shared_ptr<api::Document> doc = api::Document::open(first);
>   const fg::Box3 box = first->program->bounds;
>   const double tolerance = norm(box.hi - box.lo) / 4000.0;  // the same for the three paths
>   const view::Camera c = b.camera(box, {0.3, -0.5, 0.8});
>   const double spacing = plane_of(c).pixel;  // a point a pixel
>   std::printf("  tolerance %.5f mm for mesh and direct, points %.4f mm apart (a pixel)\n",
>               tolerance, spacing);
>
>   // Before the drag: everything from nothing.
>   Bench::Mesh mesh = b.mesh(first, tolerance);
>   Bench::Direct direct = b.direct(first, c, tolerance, nullptr);
>   Bench::Points points = b.points(first, spacing, nullptr, nullptr);
>   if (b.failed) {
>     std::printf("  a first picture failed\n");
>     return;
>   }
>   std::printf(
>       "  first picture: mesh %.3f s (%zu triangles), direct %.3f s (cells %.3f s, rays %.3f s), "
>       "points %.3f s (%zu points)\n",
>       mesh.seconds, mesh.job->surface().triangles.size() / 3, direct.seconds,
>       direct.job->seconds_cells(), direct.job->seconds_rays(), points.seconds,
>       points.job->cache()->points.size());
>   gpu_line("mesh", mesh.job->gpu());
>   gpu_line("direct", direct.job->gpu());
>   gpu_line("points", points.job->gpu());
>   b.memory("after the first pictures");
>   std::printf("  on the page: mesh %.2f MB, direct %.2f MB a picture, points %.2f MB\n",
>               megabytes(bytes_of(mesh.job->surface())), megabytes(bytes_of(direct.job->view())),
>               megabytes(bytes_of(*points.job->cache())));
>   b.compare(*first, c, mesh.job->surface(), direct.job->view(), *points.job->cache());
>
>   // The drag. The plate ends at x = 30.
>   std::shared_ptr<const api::Scene> before = first;
>   std::shared_ptr<const view::WitnessCache> cache = points.job->cache();
>   double sum_mesh = 0.0;
>   double sum_direct = 0.0;
>   double sum_points = 0.0;
>   double sum_fresh = 0.0;
>   int steps = 0;
>   for (const double x : {17.0, 20.5, 24.0, 26.0, 29.0, 33.0, 37.0}) {
>     std::string why;
>     const api::NewSize size{"hole_x", x};
>     const Clock::time_point start = Clock::now();
>     if (!doc->set(std::span<const api::NewSize>(&size, 1), why)) {
>       std::printf("  hole to x = %g refused: %s\n", x, why.c_str());
>       b.failed = true;
>       return;
>     }
>     const double edit = since(start);
>     const std::shared_ptr<const api::Scene> now = doc->scene();
>     mesh = b.mesh(now, tolerance);
>     direct = b.direct(now, c, tolerance, nullptr);
>     points = b.points(now, spacing, cache, before);
>     const Bench::Points fresh = b.points(now, spacing, nullptr, nullptr);
>     if (b.failed) {
>       std::printf("  a picture failed at x = %g\n", x);
>       return;
>     }
>     const view::Refilled& did = points.job->refilled();
>     // The refilled cache against a new one. A kept witness keeps the ends it was given under the
>     // design before, and the GPU's answers for the same place can differ in their last digits
>     // from one design to the next. So two numbers: the points that differ at all, and those that
>     // differ by more than the GPU was allowed (kAllowance), or in anything but where an end lies.
>     const std::vector<view::Witness>& again = points.job->cache()->points;
>     const std::vector<view::Witness>& anew = fresh.job->cache()->points;
>     std::uint64_t differ = again.size() != anew.size();
>     std::uint64_t beyond = differ;
>     double most = 0.0;
>     for (std::size_t n = 0; again.size() == anew.size() && n < anew.size(); ++n) {
>       if (again[n] == anew[n]) continue;
>       ++differ;
>       view::Witness one = again[n];
>       view::Witness other = anew[n];
>       one.ends = {};
>       other.ends = {};
>       bool far = !(one == other);
>       for (std::uint8_t k = 0; !far && k < anew[n].ended; ++k) {
>         const double off = std::abs(again[n].ends[k].at - anew[n].ends[k].at);
>         most = std::max(most, off);
>         far = off > kAllowance || norm(again[n].ends[k].along - anew[n].ends[k].along) > 1e-3;
>       }
>       beyond += far;
>     }
>     std::printf(
>         "  hole to x = %-4g edit %.4f s | to the picture: mesh %.3f s, direct %.3f s "
>         "(cells %.3f, rays %.3f), points refilled %.3f s (%llu of %zu cells%s), points "
>         "from nothing %.3f s, refill differs from new at %llu, by more than the GPU's "
>         "allowance at %llu (an end by at most %.2g mm)\n",
>         x, edit, mesh.seconds, direct.seconds, direct.job->seconds_cells(),
>         direct.job->seconds_rays(), points.seconds, static_cast<unsigned long long>(did.cells),
>         cache->cells.cells.size(), did.done ? "" : ", not a refill", fresh.seconds,
>         static_cast<unsigned long long>(differ), static_cast<unsigned long long>(beyond), most);
>     b.compare(*now, c, mesh.job->surface(), direct.job->view(), *points.job->cache());
>     sum_mesh += mesh.seconds;
>     sum_direct += direct.seconds;
>     sum_points += points.seconds;
>     sum_fresh += fresh.seconds;
>     ++steps;
>     b.engine->forget(before);
>     before = now;
>     cache = points.job->cache();
>   }
>   std::printf(
>       "  mean of %d steps, edit to picture: mesh %.3f s, direct %.3f s, points refilled %.3f s "
>       "(from nothing %.3f s)\n",
>       steps, sum_mesh / steps, sum_direct / steps, sum_points / steps, sum_fresh / steps);
>
>   // Turns of the camera on the last state. The direct view keeps its coarse cells.
>   const std::shared_ptr<const view::Occupancy> cells = direct.job->occupancy();
>   double sum_turn = 0.0;
>   int turns = 0;
>   for (const Vec3& from :
>        {Vec3{1.0, 0.2, 0.15}, Vec3{-0.6, 0.7, -0.4}, Vec3{0.1, 0.9, 0.4}, Vec3{-0.8, -0.3, 0.5}}) {
>     const view::Camera turned = b.camera(box, from);
>     const Bench::Direct again = b.direct(before, turned, tolerance, cells);
>     if (b.failed) return;
>     std::printf("  turn %d: direct %.3f s (cells %.3f, rays %.3f). Mesh and points: no request\n",
>                 turns + 1, again.seconds, again.job->seconds_cells(), again.job->seconds_rays());
>     b.compare(*before, turned, mesh.job->surface(), again.job->view(), *cache);
>     sum_turn += again.seconds;
>     ++turns;
>   }
>   std::printf("  mean of %d turns: direct %.3f s, mesh 0 requests, points 0 requests\n", turns,
>               sum_turn / turns);
>   b.memory("after the drag");
>   b.engine->forget(before);
> }
>
> void spring(Bench& b, const std::string& file) {
>   std::printf("SPRING: a file with freeform faces, from the side and at two grazing angles\n");
>   const Clock::time_point start = Clock::now();
>   const auto load = b.engine->load_file(file);
>   if (load->wait() != api::JobState::Succeeded || load->scene() == nullptr ||
>       load->scene()->program == nullptr) {
>     std::printf("  not loaded\n");
>     b.failed = true;
>     return;
>   }
>   const std::shared_ptr<const api::Scene> scene = load->scene();
>   const fg::Box3 box = scene->program->bounds;
>   const Vec3 size = box.hi - box.lo;
>   std::printf("  loaded in %.2f s\n", since(start));
>   std::fflush(stdout);
>   // The axis of the coil: the side of the box that differs most from the other two.
>   const double sides[3] = {size.x, size.y, size.z};
>   int axis = 0;
>   double most = -1.0;
>   for (int k = 0; k < 3; ++k) {
>     const double apart =
>         std::min(std::abs(sides[k] - sides[(k + 1) % 3]), std::abs(sides[k] - sides[(k + 2) % 3]));
>     if (apart > most) {
>       most = apart;
>       axis = k;
>     }
>   }
>   const double tolerance = norm(size) / 4000.0;
>   const auto towards = [&](double degrees) {  // the angle between the line of sight and the axis
>     const double a = degrees * 3.14159265358979323846 / 180.0;
>     double v[3] = {0.0, 0.0, 0.0};
>     v[axis] = std::cos(a);
>     v[(axis + 1) % 3] = std::sin(a);
>     return Vec3{v[0], v[1], v[2]};
>   };
>   const view::Camera side = b.camera(box, towards(90.0));
>   const double spacing = plane_of(side).pixel;
>   std::printf("  tolerance %.5f mm for mesh and direct, points %.4f mm apart (a pixel)\n",
>               tolerance, spacing);
>
>   const Bench::Mesh mesh = b.mesh(scene, tolerance);
>   std::printf("  mesh after %.3f s\n", mesh.seconds);
>   std::fflush(stdout);
>   const Bench::Direct direct = b.direct(scene, side, tolerance, nullptr);
>   std::printf("  direct after %.3f s\n", direct.seconds);
>   std::fflush(stdout);
>   const Bench::Points points = b.points(scene, spacing, nullptr, nullptr);
>   std::printf("  points after %.3f s\n", points.seconds);
>   std::fflush(stdout);
>   if (b.failed) {
>     std::printf("  a first picture failed\n");
>     return;
>   }
>   std::printf(
>       "  first picture: mesh %.3f s (%zu triangles), direct %.3f s (cells %.3f s, rays %.3f s), "
>       "points %.3f s (%zu points, %zu cells without one)\n",
>       mesh.seconds, mesh.job->surface().triangles.size() / 3, direct.seconds,
>       direct.job->seconds_cells(), direct.job->seconds_rays(), points.seconds,
>       points.job->cache()->points.size(), points.job->cache()->open.size());
>   gpu_line("mesh", mesh.job->gpu());
>   gpu_line("direct", direct.job->gpu());
>   gpu_line("points", points.job->gpu());
>   b.memory("with the spring loaded");
>   std::printf("  on the page: mesh %.2f MB, direct %.2f MB a picture, points %.2f MB\n",
>               megabytes(bytes_of(mesh.job->surface())), megabytes(bytes_of(direct.job->view())),
>               megabytes(bytes_of(*points.job->cache())));
>   std::printf("  from the side (90 degrees to the axis):\n");
>   b.compare(*scene, side, mesh.job->surface(), direct.job->view(), *points.job->cache());
>   for (const double degrees : {30.0, 12.0}) {
>     const view::Camera grazing = b.camera(box, towards(degrees));
>     const Bench::Direct again = b.direct(scene, grazing, tolerance, direct.job->occupancy());
>     if (b.failed) return;
>     std::printf(
>         "  at %g degrees to the axis: direct %.3f s (cells %.3f, rays %.3f). Mesh and "
>         "points: no request\n",
>         degrees, again.seconds, again.job->seconds_cells(), again.job->seconds_rays());
>     b.compare(*scene, grazing, mesh.job->surface(), again.job->view(), *points.job->cache());
>   }
>   b.engine->forget(scene);
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   const unsigned all = std::max(1U, std::thread::hardware_concurrency());
>   api::EngineConfig config;
>   config.threads = std::min(4U, all > 4 ? all - 4 : 1U);
>   config.gpu = true;
>   Bench b;
>   std::string spring_file;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     if (arg == "--threads" && i + 1 < argc) {
>       config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
>     } else if (arg == "--no-gpu") {
>       config.gpu = false;
>     } else if (arg == "--rows" && i + 1 < argc) {
>       b.rows = static_cast<std::uint32_t>(std::clamp(std::atoi(argv[++i]), 12, 720));
>     } else if (arg == "--spring" && i + 1 < argc) {
>       spring_file = argv[++i];
>     } else if (arg == "--no-plate") {
>       b.with_plate = false;
>     } else {
>       std::fputs(
>           "fg_surface_paths [--threads n] [--no-gpu] [--rows n] [--no-plate] [--spring <file>]\n",
>           stderr);
>       return 1;
>     }
>   }
>   b.threads = config.threads;
>   b.engine = api::Engine::create(config);
>   std::printf("fg_surface_paths: %u threads, GPU %s, pictures of %u x %u\n", config.threads,
>               config.gpu ? "asked for" : "not asked for", b.rows * 4 / 3, b.rows);
>   if (b.with_plate) plate(b);
>   if (!spring_file.empty()) spring(b, spring_file);
>   return b.failed ? 1 : 0;
> }
> ```
<!-- context:end -->

## Connections
- [[Bench]] - `contains` [EXTRACTED]
- [[Clock_1]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Picture]] - `contains` [EXTRACTED]
- [[Plane]] - `contains` [EXTRACTED]
- [[Seen_2]] - `contains` [EXTRACTED]
- [[Tally_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bytes_of()_1]] - `contains` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[drawn()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gpu_line()]] - `contains` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[judged()]] - `contains` [EXTRACTED]
- [[least()_3]] - `contains` [EXTRACTED]
- [[main()_13]] - `contains` [EXTRACTED]
- [[megabytes()_2]] - `contains` [EXTRACTED]
- [[plane_of()]] - `contains` [EXTRACTED]
- [[plate()_1]] - `contains` [EXTRACTED]
- [[print()_2]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[seen()]] - `contains` [EXTRACTED]
- [[since()_7]] - `contains` [EXTRACTED]
- [[spring()]] - `contains` [EXTRACTED]
- [[stduint8_t]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[truth_of()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185