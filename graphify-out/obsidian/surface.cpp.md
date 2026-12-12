---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# surface.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/surface.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp) · 973 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `7377b1b0a` · drawing: no piece of a question is full of the points that take long
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-08 · `a2c00703d` · mesh: cut triangles where one face runs smoothly into the next
- 2026-12-07 · `2f4425a7a` · Engine: the GPU answers where an error is allowed, and draws the surface
- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (973 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/mesh/surface.h"
>
> #include <algorithm>
> #include <array>
> #include <chrono>
> #include <cmath>
> #include <cstring>
> #include <functional>
> #include <limits>
> #include <map>
> #include <numeric>
> #include <span>
> #include <string>
> #include <tuple>
> #include <unordered_map>
> #include <unordered_set>
> #include <utility>
>
> #include "elements.h"
> #include "faces.h"
>
> namespace fg::mesh {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr std::uint32_t kNone = 0xffffffffU;
>
> using Clock = std::chrono::steady_clock;
> double since(Clock::time_point t) {
>   return std::chrono::duration<double>(Clock::now() - t).count();
> }
>
> // ------------------------------------------------------------------------------ asking the engine
> // The evaluator with a memory: the surface is built in rounds, and most points of a round were
> // asked in the one before.
> class Field {
>  public:
>   Field(const eval::Evaluator& evaluator, JobContext& job) : evaluator_(evaluator), job_(job) {}
>   // How far off a certified value may be. The bound says it, and it counts.
>   void within(double mm) { within_ = mm; }
>   double waited() const { return waited_; }  // for the field's answers, seconds
>   // After each piece of a question: how many of its new points have their answers.
>   std::function<void(std::size_t done, std::size_t of)> on_piece;
>
>   // One sample per point. After a cancel the samples are empty ones.
>   std::vector<eval::Sample> ask(std::span<const Vec3> points, eval::Certify certify) {
>     Memory& m = certify == eval::Certify::None ? plain_ : certified_;
>     std::vector<std::uint32_t> at(points.size());
>     std::vector<Vec3> fresh;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const std::uint32_t next = static_cast<std::uint32_t>(m.samples.size() + fresh.size());
>       const auto [it, added] = m.index.try_emplace(points[i], next);
>       if (added) fresh.push_back(points[i]);
>       at[i] = it->second;
>     }
>     const std::size_t base = m.samples.size();
>     m.samples.resize(base + fresh.size());
>     eval::EvalOptions options;
>     options.certify = certify;
>     options.within_mm = within_;
>     const std::size_t kPiece = evaluator_.batch();
>     const Clock::time_point start = Clock::now();
>     if (on_piece && !fresh.empty()) on_piece(0, fresh.size());
>     // Pieces of about half a second, so that the bar moves and a cancel is heard, and never
>     // larger than the evaluator's own. An answer does not depend on the piece it was asked in.
>     // Points that take long lie together, as near a freeform face. So where the processor answers
>     // (it has small pieces) a piece takes points from all over the question, and the first one of
>     // a question is small: how long it took says how many points the next one may have. With the
>     // GPU the order stays: spread out, drawings of public parts took up to 13% longer.
>     const bool one_by_one = kPiece <= kSmall;
>     const std::size_t stride = one_by_one ? spread(fresh.size()) : 1;
>     std::vector<Vec3> some;
>     std::vector<eval::Sample> answers;
>     piece_ = one_by_one ? std::min(piece_, kFirst) : piece_;
>     for (std::size_t from = 0, n = 0; from < fresh.size() && !job_.cancelled(); from += n) {
>       n = std::min(std::min(piece_, kPiece), fresh.size() - from);
>       some.resize(n);
>       answers.assign(n, {});
>       for (std::size_t k = 0; k < n; ++k) some[k] = fresh[(from + k) * stride % fresh.size()];
>       const Clock::time_point asked = Clock::now();
>       evaluator_.eval(some, options, answers);
>       const double took = since(asked);
>       for (std::size_t k = 0; k < n; ++k) {
>         m.samples[base + (from + k) * stride % fresh.size()] = answers[k];
>       }
>       const double fits = took > 0.0 ? 0.5 * static_cast<double>(n) / took : 4.0 * n;
>       piece_ = std::clamp<std::size_t>(static_cast<std::size_t>(std::min(fits, 4.0 * n)), kLeast,
>                                        std::max(kPiece, kLeast));
>       if (on_piece) on_piece(from + n, fresh.size());
>     }
>     waited_ += since(start);
>     std::vector<eval::Sample> out(points.size());
>     for (std::size_t i = 0; i < points.size(); ++i) out[i] = m.samples[at[i]];
>     return out;
>   }
>
>   // Moves every point onto the surface, as far as the field leads it there.
>   void project(std::vector<Vec3>& points, int steps) {
>     for (int step = 0; step < steps; ++step) {
>       const std::vector<eval::Sample> s = ask(points, eval::Certify::None);
>       for (std::size_t i = 0; i < points.size(); ++i) {
>         if (std::isfinite(s[i].value)) points[i] = points[i] - s[i].value * s[i].gradient;
>       }
>     }
>   }
>
>   // For every point an upper bound of its distance to the true surface. Where the engine
>   // certifies the distance it is that. Elsewhere the field is a lower bound only, so the point is
>   // led towards the surface, and the way there is added. On an edge, and where two faces
>   // coincide, no distance is certified at all. But a point that is certainly inside and one that
>   // is certainly outside, both within `step_mm`, have the surface between them. Infinite: none of
>   // this gave a bound.
>   std::vector<double> upper(std::span<const Vec3> points, double step_mm) {
>     std::vector<double> out(points.size(), kInf);
>     std::vector<Vec3> at(points.begin(), points.end());
>     std::vector<std::size_t> open(points.size());
>     for (std::size_t i = 0; i < open.size(); ++i) open[i] = i;
>     for (int step = 0; step < 4 && !open.empty(); ++step) {
>       std::vector<Vec3> now;
>       for (const std::size_t i : open) now.push_back(at[i]);
>       const std::vector<eval::Sample> s = ask(now, eval::Certify::Witness);
>       std::vector<std::size_t> left;
>       for (std::size_t k = 0; k < open.size(); ++k) {
>         const std::size_t i = open[k];
>         if (s[k].status == eval::Status::Certified) {
>           out[i] = norm(at[i] - points[i]) + std::abs(s[k].value) + s[k].error_bound;
>         } else if (std::isfinite(s[k].value)) {
>           at[i] = at[i] - s[k].value * s[k].gradient;
>           left.push_back(i);
>         }
>       }
>       open = std::move(left);
>     }
>     // Eight directions that no plane of a usual part holds.
>     const double len = std::sqrt(0.53 * 0.53 + 0.57 * 0.57 + 0.63 * 0.63) * (1.0 + 1e-12);
>     const double a = 0.53 * step_mm / len;
>     const double b = 0.57 * step_mm / len;
>     const double c = 0.63 * step_mm / len;
>     std::vector<Vec3> around;
>     for (const std::size_t i : open) {
>       for (int k = 0; k < 8; ++k) {
>         around.push_back(at[i] +
>                          Vec3{(k & 1) != 0 ? a : -a, (k & 2) != 0 ? b : -b, (k & 4) != 0 ? c : -c});
>       }
>     }
>     const std::vector<eval::Sample> s = ask(around, eval::Certify::None);
>     for (std::size_t n = 0; n < open.size(); ++n) {
>       bool inside = false;
>       bool outside = false;
>       for (std::size_t k = 8 * n; k < 8 * n + 8; ++k) {
>         inside = inside || s[k].value < -s[k].error_bound;
>         outside = outside || s[k].value > s[k].error_bound;
>       }
>       if (inside && outside) out[open[n]] = norm(at[open[n]] - points[open[n]]) + step_mm;
>     }
>     return out;
>   }
>
>  private:
>   struct Hash {
>     std::size_t operator()(const Vec3& p) const {
>       std::uint64_t bits[3];
>       std::memcpy(bits, &p, sizeof bits);
>       std::uint64_t h = 0x9e3779b97f4a7c15ULL;
>       for (const std::uint64_t b : bits) {
>         h = (h ^ b) * 0xff51afd7ed558ccdULL;
>         h ^= h >> 32;
>       }
>       return static_cast<std::size_t>(h);
>     }
>   };
>   struct Memory {
>     std::unordered_map<Vec3, std::uint32_t, Hash> index;
>     std::vector<eval::Sample> samples;
>   };
>   const eval::Evaluator& evaluator_;
>   JobContext& job_;
>   double within_ = 0.0;
>   double waited_ = 0.0;
>   // Steps of this many, round and round, reach each of `n` places once, all over them from the
>   // start on.
>   static std::size_t spread(std::size_t n) {
>     std::size_t stride =
>         std::max<std::size_t>(1, static_cast<std::size_t>(0.6180339887 * static_cast<double>(n)));
>     while (std::gcd(stride, n) > 1) ++stride;
>     return stride;
>   }
>   // Points to ask at once: it grows or shrinks with the evaluator's speed.
>   static constexpr std::size_t kLeast = 256;
>   static constexpr std::size_t kFirst = 1024;
>   static constexpr std::size_t kSmall = std::size_t{1} << 14;  // the processor's batch is no larger
>   std::size_t piece_ = kFirst;
>   Memory plain_;
>   Memory certified_;
> };
>
> // ------------------------------------------------------------------------------------- the octree
> struct Cell {
>   std::uint32_t x = 0, y = 0, z = 0, size = 0;  // in units of the smallest cell
>   std::uint32_t child = kNone;                  // the first of eight
>   std::uint32_t near = 0, near_count = 0;       // the elements that may reach into it
>   bool live = false;                            // the surface may pass through it
> };
>
> // A surface that passes through a cell, as a plane.
> struct Sheet {
>   Vec3 n;
>   Vec3 p;
>   eval::PatchId patch;
>   bool flat = true;
>   std::uint32_t count = 0;
> };
>
> // Where the surface crosses an edge of the octree.
> struct Crossing {
>   Vec3 p;
>   Vec3 n;
>   eval::PatchId patch;
>   std::array<std::uint32_t, 4> cells{};  // around the edge, counter-clockwise seen from outside
> };
>
> Vec3 unit(const Vec3& v, const Vec3& otherwise) {
>   const double l = norm(v);
>   return l > 0.0 && std::isfinite(l) ? v / l : otherwise;
> }
>
> // The point nearest to m that lies on all the sheets, or as near to all of them as can be.
> Vec3 meet(const std::vector<Sheet>& sheets, const Vec3& m) {
>   double a[3][3] = {};
>   double b[3] = {};
>   for (const Sheet& s : sheets) {
>     const double n[3] = {s.n.x, s.n.y, s.n.z};
>     const double d = dot(s.n, s.p - m);
>     for (int i = 0; i < 3; ++i) {
>       b[i] += d * n[i];
>       for (int j = 0; j < 3; ++j) a[i][j] += n[i] * n[j];
>     }
>   }
>   // Jacobi's method: the eigenvectors of a end up in the columns of v.
>   double v[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
>   for (int sweep = 0; sweep < 12; ++sweep) {
>     for (int p = 0; p < 2; ++p) {
>       for (int q = p + 1; q < 3; ++q) {
>         if (std::abs(a[p][q]) < 1e-18) continue;
>         const double theta = (a[q][q] - a[p][p]) / (2.0 * a[p][q]);
>         const double t = (theta >= 0 ? 1.0 : -1.0) / (std::abs(theta) + hypot2(theta, 1.0));
>         const double c = 1.0 / hypot2(t, 1.0);
>         const double s = t * c;
>         for (int k = 0; k < 3; ++k) {
>           const double x = a[k][p];
>           const double y = a[k][q];
>           a[k][p] = c * x - s * y;
>           a[k][q] = s * x + c * y;
>         }
>         for (int k = 0; k < 3; ++k) {
>           const double x = a[p][k];
>           const double y = a[q][k];
>           a[p][k] = c * x - s * y;
>           a[q][k] = s * x + c * y;
>           const double g = v[k][p];
>           const double h = v[k][q];
>           v[k][p] = c * g - s * h;
>           v[k][q] = s * g + c * h;
>         }
>       }
>     }
>   }
>   // Directions the sheets say nothing about are left alone.
>   const double most = std::max({a[0][0], a[1][1], a[2][2]});
>   Vec3 out = m;
>   for (int k = 0; k < 3; ++k) {
>     if (!(a[k][k] > 0.005 * most)) continue;
>     const double t = (v[0][k] * b[0] + v[1][k] * b[1] + v[2][k] * b[2]) / a[k][k];
>     out = out + t * Vec3{v[0][k], v[1][k], v[2][k]};
>   }
>   return out;
> }
>
> class Builder {
>  public:
>   Builder(const compile::Program& program, const eval::Evaluator& evaluator,
>           const SurfaceOptions& options, JobContext& job)
>       : elements_(program), field_(evaluator, job), options_(options), job_(job) {
>     const Vec3 size = program.bounds.hi - program.bounds.lo;
>     longest_ = std::max({size.x, size.y, size.z});
>     out_.tolerance = options.tolerance > 0.0 ? options.tolerance : norm(size) / 4000.0;
>     field_.within(out_.tolerance / 4);
>     only_solids_ = std::none_of(program.tape.begin(), program.tape.end(), [](const auto& i) {
>       return i.op != compile::Op::Leaf && i.op != compile::Op::Min;
>     });
>     for (std::uint32_t e = 0; e < elements_.size(); ++e) {
>       only_solids_ = only_solids_ && elements_.blob(e);
>     }
>     // The smallest cell is about two tolerances wide. The grid stands a little off centre, so
>     // that its planes do not fall into the planes of a symmetric part.
>     const double side = 1.1 * longest_;
>     while (side / units_ > 2.0 * out_.tolerance && units_ < 4096) units_ *= 2;
>     unit_ = side / units_;
>     out_.smallest_cell = unit_;
>     const Vec3 centre = 0.5 * (program.bounds.lo + program.bounds.hi);
>     origin_ = centre - Vec3{0.5 * side, 0.5 * side, 0.5 * side} + unit_ * Vec3{0.382, 0.414, 0.446};
>     field_.on_piece = [this](std::size_t done, std::size_t of) { say(done, of); };
>   }
>
>   Surface run() {
>     Cell root;
>     root.size = units_;
>     root.near_count = static_cast<std::uint32_t>(elements_.size());
>     for (std::uint32_t e = 0; e < elements_.size(); ++e) near_.push_back(e);
>     cells_.push_back(root);
>     started_ = Clock::now();
>     begin(0, "");
>     SurfaceTimes& t = out_.times;
>     Clock::time_point at = Clock::now();
>     grow({0});
>     t.grow += since(at);
>     constexpr int kRounds = 10;
>     for (int round = 0; round < kRounds && !job_.cancelled(); ++round) {
>       round_ = round + 1;
>       t.rounds = round + 1;
>       at = Clock::now();
>       begin(0, "where the surface crosses the cells");
>       find_crossings();
>       t.crossings += since(at);
>       at = Clock::now();
>       begin(1, "corners");
>       place_corners();
>       t.corners += since(at);
>       at = Clock::now();
>       begin(2, "triangles");
>       make_triangles();
>       t.triangles += since(at);
>       at = Clock::now();
>       begin(3, "checking the triangles");
>       const std::vector<std::uint32_t> again = check_triangles();
>       t.check += since(at);
>       if (again.empty() || round + 1 == kRounds) break;
>       if (options_.on_round && !job_.cancelled() &&
>           since(pictured_ ? last_picture_ : started_) >=
>               (pictured_ ? options_.picture_every : options_.first_picture)) {
>         at = Clock::now();
>         picture();
>         t.write += since(at);
>       }
>       at = Clock::now();
>       begin(4, "finer cells");
>       std::vector<std::uint32_t> fresh;
>       for (const std::uint32_t c : again) split(c, fresh);
>       if (fresh.empty()) break;
>       grow(std::move(fresh));
>       t.grow += since(at);
>     }
>     if (job_.cancelled()) {
>       Surface none;
>       none.note = "cancelled";
>       return none;
>     }
>     at = Clock::now();
>     job_.report("writing the triangles", last_);
>     write(out_, triangles_);
>     t.write += since(at);
>     t.field = field_.waited();
>     return std::move(out_);
>   }
>
>  private:
>   Vec3 place(double x, double y, double z) const { return origin_ + unit_ * Vec3{x, y, z}; }
>
>   void split(std::uint32_t c, std::vector<std::uint32_t>& fresh) {
>     if (cells_[c].size < 2) return;
>     if (cells_.size() + 8 > options_.max_cells) {
>       out_.limited = true;
>       return;
>     }
>     const std::uint32_t first = static_cast<std::uint32_t>(cells_.size());
>     const Cell parent = cells_[c];
>     cells_[c].child = first;
>     cells_[c].live = false;
>     for (std::uint32_t k = 0; k < 8; ++k) {
>       Cell child = parent;
>       child.size = parent.size / 2;
>       child.x += (k & 1) != 0 ? child.size : 0;
>       child.y += (k & 2) != 0 ? child.size : 0;
>       child.z += (k & 4) != 0 ? child.size : 0;
>       child.live = false;
>       cells_.push_back(child);
>       fresh.push_back(first + k);
>     }
>   }
>
>   // Refines the given cells until none of them can hide anything: at most one smooth piece of
>   // surface in a cell, or two or three that meet at a clear angle.
>   void grow(std::vector<std::uint32_t> queue) {
>     while (!queue.empty() && !job_.cancelled()) {
>       std::vector<std::uint32_t> reached;
>       std::vector<char> enough;
>       std::vector<Vec3> centres;
>       for (const std::uint32_t c : queue) {
>         const std::uint32_t begin = static_cast<std::uint32_t>(near_.size());
>         const bool ok = look(c);
>         cells_[c].near = begin;
>         cells_[c].near_count = static_cast<std::uint32_t>(near_.size()) - begin;
>         if (cells_[c].near_count == 0) continue;
>         reached.push_back(c);
>         enough.push_back(ok ? 1 : 0);
>         centres.push_back(centre(c));
>       }
>       // The engine's word: a cell that is farther from the surface than its corners reach is
>       // empty, whatever pieces pass through it (a piece can lie inside the material).
>       const std::vector<eval::Sample> s = field_.ask(centres, eval::Certify::None);
>       std::vector<std::uint32_t> next;
>       for (std::size_t i = 0; i < reached.size(); ++i) {
>         const double reach = 0.8660254037844387 * unit_ * cells_[reached[i]].size;
>         if (std::abs(s[i].value) - s[i].error_bound > reach * (1.0 + 1e-9)) continue;
>         cells_[reached[i]].live = true;
>         if (enough[i] == 0) split(reached[i], next);
>       }
>       queue = std::move(next);
>     }
>   }
>   Vec3 centre(std::uint32_t c) const {
>     const Cell& k = cells_[c];
>     return place(k.x + 0.5 * k.size, k.y + 0.5 * k.size, k.z + 0.5 * k.size);
>   }
>
>   // Appends the elements that reach into a cell to near_. True when the cell is fine enough.
>   bool look(std::uint32_t c) {
>     const Cell cell = cells_[c];
>     const Vec3 from = centre(c);
>     const double half = 0.5 * unit_ * cell.size;
>     const double reach = 1.7320508075688772 * half;
>     const double thin = out_.tolerance;
>     bool ok = cell.size <= units_ / 8;
>     if (only_solids_) {
>       // Nothing to see here that the field does not say: grow() asks it next, and it is as near as
>       // the nearest solid.
>       for (std::uint32_t i = 0; i < cell.near_count; ++i) near_.push_back(near_[cell.near + i]);
>       return ok && cell.size <= std::max(1U, units_ / 128);
>     }
>     struct Kept {
>       Seen seen;
>       std::uint32_t element;
>     };
>     std::vector<Kept> kept;
>     for (std::uint32_t i = 0; i < cell.near_count; ++i) {
>       const std::uint32_t e = near_[cell.near + i];
>       const Seen s = elements_.see(e, from);
>       if (s.distance > reach * (1.0 + 1e-9)) continue;
>       if (elements_.blob(e)) {
>         near_.push_back(e);
>         if (cell.size > std::max(1U, units_ / 128)) ok = false;
>         continue;
>       }
>       // How far the cell itself reaches towards the element. The inside of a curved wall comes
>       // nearer than the plane that touches it at its nearest point.
>       const double support =
>           half * (std::abs(s.toward.x) + std::abs(s.toward.y) + std::abs(s.toward.z));
>       if (s.distance > (support + reach * reach / s.radius) * (1.0 + 1e-9)) continue;
>       near_.push_back(e);
>       if (2.0 * half > 0.5 * s.radius) ok = false;
>       bool one_more = true;
>       for (const Kept& k : kept) {
>         const double along = dot(s.normal, k.seen.normal);
>         if ((along > 0.995 && std::abs(dot(s.point - k.seen.point, s.normal)) <= thin) ||
>             (along > 0.8 && elements_.same_skin(e, k.element))) {
>           one_more = false;  // the same surface going on, as far as the eye can tell
>           break;
>         }
>       }
>       if (!one_more) continue;
>       for (const Kept& k : kept) {
>         if (std::abs(dot(s.normal, k.seen.normal)) > 0.9) ok = false;
>       }
>       kept.push_back({s, e});
>     }
>     return ok && kept.size() <= 3;
>   }
>
>   // The cell that holds a point given in half units.
>   std::uint32_t locate(std::int64_t x, std::int64_t y, std::int64_t z) const {
>     const std::int64_t end = std::int64_t{2} * units_;
>     if (x < 0 || y < 0 || z < 0 || x >= end || y >= end || z >= end) return kNone;
>     std::uint32_t c = 0;
>     while (cells_[c].child != kNone) {
>       const Cell& k = cells_[c];
>       const std::uint32_t half = k.size / 2;
>       c = k.child + (x >= 2 * std::int64_t{k.x + half} ? 1U : 0U) +
>           (y >= 2 * std::int64_t{k.y + half} ? 2U : 0U) +
>           (z >= 2 * std::int64_t{k.z + half} ? 4U : 0U);
>     }
>     return c;
>   }
>
>   // Every edge of the octree that no finer cell divides and whose ends are on different sides.
>   void find_crossings() {
>     crossings_.clear();
>     out_.open = 0;
>     std::vector<std::uint32_t> live;
>     std::vector<Vec3> corners;
>     for (std::uint32_t c = 0; c < cells_.size(); ++c) {
>       if (!cells_[c].live) continue;
>       live.push_back(c);
>       const Cell& k = cells_[c];
>       for (std::uint32_t i = 0; i < 8; ++i) {
>         corners.push_back(place(k.x + ((i & 1) != 0 ? k.size : 0),
>                                 k.y + ((i & 2) != 0 ? k.size : 0),
>                                 k.z + ((i & 4) != 0 ? k.size : 0)));
>       }
>     }
>     const std::vector<eval::Sample> at = field_.ask(corners, eval::Certify::None);
>     const auto known = [](const eval::Sample& s) {
>       return std::isfinite(s.value) && std::isfinite(s.error_bound);
>     };
>
>     struct Root {
>       Vec3 in, out;  // the ends, on either side of the surface
>       double v_in, v_out;
>       eval::Sample s;
>       Vec3 p;
>       bool done = false;
>     };
>     std::vector<Root> roots;
>     std::unordered_set<std::uint64_t> seen;
>     for (std::size_t l = 0; l < live.size(); ++l) {
>       const Cell k = cells_[live[l]];
>       for (std::uint32_t axis = 0; axis < 3; ++axis) {
>         const std::uint32_t u = (axis + 1) % 3;
>         const std::uint32_t v = (axis + 2) % 3;
>         for (std::uint32_t side = 0; side < 4; ++side) {
>           const std::uint32_t i = ((side & 1) << u) | ((side >> 1) << v);
>           const eval::Sample& a = at[8 * l + i];
>           const eval::Sample& b = at[8 * l + (i | (1U << axis))];
>           const bool sure = known(a) && known(b);
>           if (sure && (a.value < 0.0) == (b.value < 0.0)) continue;
>           std::uint32_t start[3] = {k.x, k.y, k.z};
>           if ((side & 1) != 0) start[u] += k.size;
>           if ((side >> 1) != 0) start[v] += k.size;
>           std::int64_t mid[3] = {2 * std::int64_t{start[0]}, 2 * std::int64_t{start[1]},
>                                  2 * std::int64_t{start[2]}};
>           mid[axis] += k.size;
>           std::array<std::uint32_t, 4> around{};
>           bool whole = true;  // no cell around it is finer
>           bool inside = true;
>           constexpr int kTurn[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
>           for (std::size_t t = 0; t < 4; ++t) {
>             std::int64_t q[3] = {mid[0], mid[1], mid[2]};
>             q[u] += kTurn[t][0];
>             q[v] += kTurn[t][1];
>             around[t] = locate(q[0], q[1], q[2]);
>             if (around[t] == kNone) {
>               inside = false;
>             } else if (cells_[around[t]].size < k.size) {
>               whole = false;
>             }
>           }
>           if (!whole) continue;
>           const std::uint64_t key = (std::uint64_t{start[0]} << 44) |
>                                     (std::uint64_t{start[1]} << 24) |
>                                     (std::uint64_t{start[2]} << 4) | axis;
>           if (!seen.insert(key).second) continue;
>           if (!sure || !inside) {
>             ++out_.open;
>             continue;
>           }
>           Crossing x;
>           x.cells = around;
>           const Vec3 pa = corners[8 * l + i];
>           const Vec3 pb = corners[8 * l + (i | (1U << axis))];
>           const bool up = a.value < 0.0;  // the outside is towards the end of the edge
>           if (!up) std::reverse(x.cells.begin(), x.cells.end());
>           crossings_.push_back(x);
>           Root r;
>           r.in = up ? pa : pb;
>           r.out = up ? pb : pa;
>           r.v_in = up ? a.value : b.value;
>           r.v_out = up ? b.value : a.value;
>           roots.push_back(r);
>         }
>       }
>     }
>
>     // The crossing itself: Newton's method along the edge, kept between the two ends.
>     const double close = 1e-4 * out_.tolerance;
>     for (Root& r : roots) r.p = r.in + (r.v_in / (r.v_in - r.v_out)) * (r.out - r.in);
>     for (int step = 0; step < 60; ++step) {
>       std::vector<std::size_t> open;
>       std::vector<Vec3> now;
>       for (std::size_t i = 0; i < roots.size(); ++i) {
>         if (roots[i].done) continue;
>         open.push_back(i);
>         now.push_back(roots[i].p);
>       }
>       if (open.empty() || job_.cancelled()) break;
>       const std::vector<eval::Sample> s = field_.ask(now, eval::Certify::None);
>       for (std::size_t k = 0; k < open.size(); ++k) {
>         Root& r = roots[open[k]];
>         r.s = s[k];
>         (s[k].value < 0.0 ? r.in : r.out) = r.p;
>         const Vec3 way = r.out - r.in;
>         const double length = norm(way);
>         if (std::abs(s[k].value) <= close || !(length > close)) {
>           r.done = true;
>           continue;
>         }
>         const Vec3 e = way / length;
>         const double slope = dot(s[k].gradient, e);
>         Vec3 next = r.in + 0.5 * way;
>         if (slope > 0.05 && step % 4 != 3) {
>           const Vec3 newton = r.p - (s[k].value / slope) * e;
>           const double t = dot(newton - r.in, e);
>           if (t > 0.0 && t < length) next = newton;
>         }
>         r.p = next;
>       }
>     }
>     for (std::size_t i = 0; i < roots.size(); ++i) {
>       crossings_[i].p = roots[i].p;
>       crossings_[i].n = unit(roots[i].s.gradient, {0.0, 0.0, 1.0});
>       crossings_[i].patch = roots[i].s.patch;
>     }
>   }
>
>   // One corner of the drawn surface for every cell that a crossing touches.
>   void place_corners() {
>     corner_of_.clear();
>     cell_of_.clear();
>     sheets_.clear();
>     std::vector<std::vector<std::uint32_t>> touching;
>     for (std::uint32_t i = 0; i < crossings_.size(); ++i) {
>       for (const std::uint32_t c : crossings_[i].cells) {
>         const auto [it, added] =
>             corner_of_.try_emplace(c, static_cast<std::uint32_t>(cell_of_.size()));
>         if (added) {
>           cell_of_.push_back(c);
>           touching.emplace_back();
>         }
>         std::vector<std::uint32_t>& list = touching[it->second];
>         if (list.empty() || list.back() != i) list.push_back(i);
>       }
>     }
>     const std::size_t n = cell_of_.size();
>     const double flat = 1e-9 * longest_;
>     sheets_.resize(n);
>     corners_.assign(n, {});
>     std::vector<Vec3> middle(n);
>     std::vector<std::vector<Sheet>> joined(n);  // sheets that go on without an edge, as one
>     for (std::size_t i = 0; i < n; ++i) {
>       for (const std::uint32_t x : touching[i]) {
>         const Crossing& k = crossings_[x];
>         middle[i] = middle[i] + k.p / static_cast<double>(touching[i].size());
>         Sheet* sheet = nullptr;
>         for (Sheet& s : sheets_[i]) {
>           if (s.patch == k.patch) sheet = &s;
>         }
>         if (sheet == nullptr) {
>           sheets_[i].push_back({k.n, k.p, k.patch, true, 1});
>           continue;
>         }
>         const Vec3 first = sheet->p / sheet->count;
>         if (dot(k.n, unit(sheet->n, k.n)) < 1.0 - 1e-12 || std::abs(dot(k.p - first, k.n)) > flat) {
>           sheet->flat = false;
>         }
>         sheet->n = sheet->n + k.n;
>         sheet->p = sheet->p + k.p;
>         ++sheet->count;
>       }
>       for (Sheet& s : sheets_[i]) {
>         s.n = unit(s.n, {0.0, 0.0, 1.0});
>         s.p = s.p / s.count;
>         Sheet* same = nullptr;
>         for (Sheet& j : joined[i]) {
>           if (dot(j.n, s.n) > 0.98) same = &j;
>         }
>         if (same == nullptr) {
>           joined[i].push_back(s);
>           continue;
>         }
>         const double w = static_cast<double>(s.count) / (s.count + same->count);
>         same->flat = same->flat && s.flat && dot(same->n, s.n) >= 1.0 - 1e-12 &&
>                      std::abs(dot(same->p - s.p, s.n)) <= flat;
>         same->n = unit(same->n + w * (s.n - same->n), s.n);
>         same->p = same->p + w * (s.p - same->p);
>         same->count += s.count;
>       }
>     }
>
>     // On a smooth surface: the middle of the crossings, led onto the surface.
>     std::vector<Vec3> smooth = middle;
>     std::vector<std::size_t> curved;
>     std::vector<Vec3> led;
>     for (std::size_t i = 0; i < n; ++i) {
>       if (joined[i].size() == 1 && joined[i][0].flat) continue;
>       curved.push_back(i);
>       led.push_back(middle[i]);
>     }
>     field_.project(led, 4);
>     for (std::size_t k = 0; k < curved.size(); ++k) {
>       if (norm(led[k] - middle[curved[k]]) <= size_of(curved[k])) smooth[curved[k]] = led[k];
>     }
>
>     // On a crease or at a corner: where the sheets meet. A curved sheet is replaced by the plane
>     // that touches it close to that point, twice.
>     corners_ = smooth;
>     std::vector<std::size_t> creased;
>     for (std::size_t i = 0; i < n; ++i) {
>       if (joined[i].size() < 2) continue;
>       creased.push_back(i);
>       corners_[i] = meet(joined[i], middle[i]);
>     }
>     for (int turn = 0; turn < 2; ++turn) {
>       std::vector<std::pair<std::size_t, std::size_t>> which;
>       std::vector<Vec3> probe;
>       for (const std::size_t i : creased) {
>         if (norm(corners_[i] - middle[i]) > 3.0 * size_of(i)) continue;
>         for (std::size_t k = 0; k < joined[i].size(); ++k) {
>           if (joined[i][k].flat) continue;
>           which.emplace_back(i, k);
>           probe.push_back(corners_[i] + 0.1 * (joined[i][k].p - corners_[i]));
>         }
>       }
>       field_.project(probe, 2);
>       const std::vector<eval::Sample> s = field_.ask(probe, eval::Certify::None);
>       for (std::size_t w = 0; w < which.size(); ++w) {
>         Sheet& sheet = joined[which[w].first][which[w].second];
>         if (dot(s[w].gradient, sheet.n) < 0.9) continue;  // it was led onto another sheet
>         sheet.n = s[w].gradient;
>         sheet.p = probe[w] - s[w].value * s[w].gradient;
>       }
>       for (const std::size_t i : creased) corners_[i] = meet(joined[i], middle[i]);
>     }
>     std::vector<Vec3> met;
>     for (const std::size_t i : creased) met.push_back(corners_[i]);
>     const std::vector<double> off = field_.upper(met, step());
>     for (std::size_t k = 0; k < creased.size(); ++k) {
>       const std::size_t i = creased[k];
>       if (off[k] > 0.5 * out_.tolerance || norm(met[k] - middle[i]) > 2.5 * size_of(i)) {
>         corners_[i] = smooth[i];
>       }
>     }
>   }
>   double size_of(std::size_t corner) const { return unit_ * cells_[cell_of_[corner]].size; }
>   double step() const { return 0.02 * out_.tolerance; }  // of the check, see Field::upper
>
>   // The cells around every crossing, as one or two triangles.
>   void make_triangles() {
>     triangles_.clear();
>     struct Four {
>       std::array<std::uint32_t, 4> c;
>       std::uint32_t crossing;
>       std::uint32_t middles;  // where its two diagonals are probed, or kNone
>     };
>     std::vector<Four> fours;
>     std::vector<Vec3> middles;
>     for (std::uint32_t x = 0; x < crossings_.size(); ++x) {
>       std::vector<std::uint32_t> ring;
>       for (const std::uint32_t c : crossings_[x].cells) {
>         const std::uint32_t corner = corner_of_.at(c);
>         if (std::find(ring.begin(), ring.end(), corner) == ring.end()) ring.push_back(corner);
>       }
>       if (ring.size() == 3) triangles_.push_back({{ring[0], ring[1], ring[2]}, x});
>       if (ring.size() != 4) continue;
>       const bool flat = std::all_of(ring.begin(), ring.end(), [&](std::uint32_t c) {
>         return std::abs(dot(corners_[c] - crossings_[x].p, crossings_[x].n)) <=
>                1e-3 * out_.tolerance;
>       });
>       fours.push_back({{ring[0], ring[1], ring[2], ring[3]}, x, kNone});
>       if (flat) continue;  // both diagonals lie in it
>       fours.back().middles = static_cast<std::uint32_t>(middles.size());
>       middles.push_back(0.5 * (corners_[ring[0]] + corners_[ring[2]]));
>       middles.push_back(0.5 * (corners_[ring[1]] + corners_[ring[3]]));
>     }
>     // Four corners can be cut along either diagonal. The one that turns a triangle over is
>     // wrong, and of two good ones the better is the one that stays closer to the surface.
>     const std::vector<double> off = field_.upper(middles, step());
>     for (std::size_t i = 0; i < fours.size(); ++i) {
>       const std::array<std::uint32_t, 4>& c = fours[i].c;
>       const Vec3& n = crossings_[fours[i].crossing].n;
>       const auto turned = [&](std::uint32_t p, std::uint32_t q, std::uint32_t r) {
>         const Vec3 k = cross(corners_[q] - corners_[p], corners_[r] - corners_[p]);
>         return dot(k, n) < -1e-12 * longest_ * longest_ ? 1 : 0;
>       };
>       const int bad02 = turned(c[0], c[1], c[2]) + turned(c[0], c[2], c[3]);
>       const int bad13 = turned(c[0], c[1], c[3]) + turned(c[1], c[2], c[3]);
>       bool first = norm(corners_[c[0]] - corners_[c[2]]) <= norm(corners_[c[1]] - corners_[c[3]]);
>       const std::uint32_t m = fours[i].middles;
>       if (m != kNone && off[m] != off[m + 1]) first = off[m] < off[m + 1];
>       if (bad02 != bad13) first = bad02 < bad13;
>       if (first) {
>         triangles_.push_back({{c[0], c[1], c[2]}, fours[i].crossing});
>         triangles_.push_back({{c[0], c[2], c[3]}, fours[i].crossing});
>       } else {
>         triangles_.push_back({{c[0], c[1], c[3]}, fours[i].crossing});
>         triangles_.push_back({{c[1], c[2], c[3]}, fours[i].crossing});
>       }
>     }
>   }
>
>   // Probes the drawn surface. Returns the cells to split around what is too far off.
>   std::vector<std::uint32_t> check_triangles() {
>     std::vector<Vec3> points = corners_;
>     std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> sides;
>     std::vector<std::array<std::uint32_t, 7>> of(triangles_.size());
>     for (std::size_t t = 0; t < triangles_.size(); ++t) {
>       const std::array<std::uint32_t, 3>& c = triangles_[t].c;
>       for (std::size_t k = 0; k < 3; ++k) {
>         const std::uint32_t a = std::min(c[k], c[(k + 1) % 3]);
>         const std::uint32_t b = std::max(c[k], c[(k + 1) % 3]);
>         const auto [it, added] =
>             sides.try_emplace({a, b}, static_cast<std::uint32_t>(points.size()));
>         if (added) points.push_back(0.5 * (corners_[a] + corners_[b]));
>         of[t][k] = c[k];
>         of[t][3 + k] = it->second;
>       }
>       of[t][6] = static_cast<std::uint32_t>(points.size());
>       points.push_back((corners_[c[0]] + corners_[c[1]] + corners_[c[2]]) / 3.0);
>     }
>     const std::vector<double> off = field_.upper(points, step());
>     out_.probed = points.size();
>     out_.farthest = 0.0;
>     out_.no_bound = 0;
>     for (const double d : off) {
>       if (std::isfinite(d)) {
>         out_.farthest = std::max(out_.farthest, d);
>       } else {
>         ++out_.no_bound;
>       }
>     }
>     std::vector<std::uint32_t> again;
>     for (std::size_t t = 0; t < triangles_.size(); ++t) {
>       triangles_[t].suspect = std::any_of(
>           of[t].begin(), of[t].end(), [&](std::uint32_t p) { return !(off[p] <= out_.tolerance); });
>       if (!triangles_[t].suspect) continue;
>       std::uint32_t most = 1;
>       for (const std::uint32_t c : triangles_[t].c) most = std::max(most, cells_[cell_of_[c]].size);
>       for (const std::uint32_t c : triangles_[t].c) {
>         if (most > 1 && cells_[cell_of_[c]].size == most) again.push_back(cell_of_[c]);
>       }
>     }
>     std::sort(again.begin(), again.end());
>     again.erase(std::unique(again.begin(), again.end()), again.end());
>     return again;
>   }
>
>   struct Triangle {
>     std::array<std::uint32_t, 3> c;  // corners
>     std::uint32_t crossing;
>     bool suspect = false;
>   };
>
>   // The bar never goes back. The search for the surface takes its first tenth, and each round
>   // half of what is left: the steps of the round one after the other, each by how many of the
>   // points it asked have their answers.
>   static constexpr int kSteps = 5;
>   void begin(int step, const char* name) {
>     step_ = step;
>     name_ = name;
>     sub_ = 0.0;
>     asks_ = 0;
>     say(0, 0);
>   }
>   // A step asks the field one or more times: the first question takes half of the step, the
>   // next half of what is left, and so on.
>   void say(std::size_t done, std::size_t of) {
>     if (of > 0) {
>       asks_ += done == 0 ? 1 : 0;
>       const double width = std::ldexp(1.0, -std::max(asks_, 1));
>       const double share = std::min(1.0, static_cast<double>(done) / static_cast<double>(of));
>       sub_ = std::max(sub_, 1.0 - 2.0 * width + width * share);
>     }
>     std::string text = "looking for the surface";
>     double at = 0.1 * sub_;
>     if (round_ > 0) {
>       const double width = 0.9 * std::ldexp(1.0, -round_);
>       at = 1.0 - 2.0 * width + width * (step_ + sub_) / kSteps;
>       text = "round " + std::to_string(round_) + ": " + name_;
>     }
>     if (of > 0) text += ", " + std::to_string(done) + " of " + std::to_string(of) + " points";
>     last_ = std::max(last_, at);
>     job_.report(text, last_);
>   }
>
>   // The triangles so far, to be shown while the drawing goes on.
>   void picture() {
>     Surface p;
>     p.tolerance = out_.tolerance;
>     p.smallest_cell = out_.smallest_cell;
>     std::vector<Triangle> copy = triangles_;
>     write(p, copy);
>     options_.on_round(std::move(p));
>     pictured_ = true;
>     last_picture_ = Clock::now();
>   }
>
>   // The result: a corner for every surface that meets at it, with that surface's normal there.
>   void write(Surface& out, std::vector<Triangle>& triangles) const {
>     std::stable_partition(triangles.begin(), triangles.end(),
>                           [](const Triangle& t) { return !t.suspect; });
>     using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
>     std::map<Key, std::uint32_t> patches;
>     std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> written;
>     for (const Triangle& t : triangles) {
>       const eval::PatchId& id = crossings_[t.crossing].patch;
>       const auto [patch, fresh] = patches.try_emplace(
>           Key{id.node(), id.face(), id.instance()}, static_cast<std::uint32_t>(out.patches.size()));
>       if (fresh) out.patches.push_back(id);
>       for (const std::uint32_t c : t.c) {
>         const auto [at, added] =
>             written.try_emplace({c, patch->second}, static_cast<std::uint32_t>(out.points.size()));
>         if (added) {
>           Vec3 n = crossings_[t.crossing].n;
>           for (const Sheet& s : sheets_[c]) {
>             if (s.patch == id) n = s.n;
>           }
>           out.points.push_back(corners_[c]);
>           out.normals.push_back(n);
>           out.patch.push_back(patch->second);
>         }
>         out.triangles.push_back(at->second);
>       }
>       out.suspect += t.suspect ? 1 : 0;
>     }
>     if (out.triangles.empty()) out.note = "no surface was found in the field";
>   }
>
>   Elements elements_;
>   Field field_;
>   SurfaceOptions options_;
>   JobContext& job_;
>   Surface out_;
>   double longest_ = 0.0;
>   bool only_solids_ = false;  // the shape is imported solids and nothing else
>   std::uint32_t units_ = 16;  // smallest cells along the side of the octree, a power of two
>   double unit_ = 0.0;         // mm
>   Vec3 origin_;
>   std::vector<Cell> cells_;
>   std::vector<std::uint32_t> near_;
>   std::vector<Crossing> crossings_;
>   std::unordered_map<std::uint32_t, std::uint32_t> corner_of_;  // by cell
>   std::vector<std::uint32_t> cell_of_;                          // by corner
>   std::vector<Vec3> corners_;
>   std::vector<std::vector<Sheet>> sheets_;  // by corner: the surfaces that pass through its cell
>   std::vector<Triangle> triangles_;
>   // The bar and the pictures.
>   int round_ = 0;
>   int step_ = 0;
>   int asks_ = 0;  // questions to the field in this step
>   const char* name_ = "";
>   double sub_ = 0.0;
>   double last_ = 0.0;
>   Clock::time_point started_;
>   Clock::time_point last_picture_;
>   bool pictured_ = false;
> };
>
> }  // namespace
>
> Surface extract(const compile::Program& program, const eval::Evaluator& evaluator,
>                 const SurfaceOptions& options, JobContext& job) {
>   const Vec3 size = program.bounds.hi - program.bounds.lo;
>   if (!program.bounds.is_finite() || !(norm(size) > 0.0) || !std::isfinite(norm(size))) {
>     Surface none;
>     none.note = "the shape has no end: there is no box to draw it in";
>     return none;
>   }
>   Surface out = Builder(program, evaluator, options, job).run();
>   const Clock::time_point at = Clock::now();
>   cut_at_faces(out, evaluator, job);
>   out.times.write += since(at);
>   return out;
> }
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Array_14]] - `imports` [EXTRACTED]
- [[Builder]] - `contains` [EXTRACTED]
- [[Cell_2]] - `contains` [EXTRACTED]
- [[Clock_1]] - `contains` [EXTRACTED]
- [[Crossing_1]] - `contains` [EXTRACTED]
- [[Field]] - `contains` [EXTRACTED]
- [[Sheet]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[elements.h]] - `imports` [EXTRACTED]
- [[extract()]] - `contains` [EXTRACTED]
- [[faces.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[meet()_1]] - `contains` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[since()_4]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[tuple_2]] - `imports` [EXTRACTED]
- [[unit()_8]] - `contains` [EXTRACTED]
- [[unordered_map_8]] - `imports` [EXTRACTED]
- [[unordered_set_1]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185