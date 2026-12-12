---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# witness.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/view/witness.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp) · 753 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (753 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/view/witness.h"
>
> #include <algorithm>
> #include <cmath>
> #include <compare>
> #include <cstddef>
> #include <cstdint>
> #include <map>
> #include <numbers>
> #include <unordered_map>
> #include <utility>
>
> namespace fg::view {
>
> namespace {
>
> constexpr int kMostMoves = 8;
>
> enum class Step : std::uint8_t { Move, Outside, Inside, Done };
>
> struct Seeker {
>   std::size_t cell = 0;  // index into the list of cells that is being filled
>   Step step = Step::Move;
>   Vec3 at;           // where the field is asked next
>   Vec3 point;        // the candidate
>   eval::Sample got;  // the field's answer at the candidate
>   int moves = 0;
> };
>
> struct Made {
>   std::vector<Witness> points;
>   std::vector<Cell> open;
>   std::uint64_t asked = 0;
> };
>
> bool same(const Interval& a, const Interval& b) { return a.lo() == b.lo() && a.hi() == b.hi(); }
>
> bool same(const compile::Leaf& a, const compile::Leaf& b) {
>   if (a.kind != b.kind || a.params != b.params || a.resource != b.resource ||
>       a.source != b.source || a.instance != b.instance || !(a.bounds == b.bounds) ||
>       a.place.identity != b.place.identity) {
>     return false;
>   }
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       if (!same(a.place.to_local.m[i][j], b.place.to_local.m[i][j])) return false;
>     }
>   }
>   return same(a.place.to_local.c.x, b.place.to_local.c.x) &&
>          same(a.place.to_local.c.y, b.place.to_local.c.y) &&
>          same(a.place.to_local.c.z, b.place.to_local.c.z);
> }
>
> Box3 grown(const Box3& b, double by) {
>   return {{b.lo.x - by, b.lo.y - by, b.lo.z - by}, {b.hi.x + by, b.hi.y + by, b.hi.z + by}};
> }
>
> // One witness for each of `cells`, or the cell among the open ones. False: cancelled.
> bool make(const std::vector<Cell>& cells, const SurfaceCells& grid,
>           const eval::Evaluator& evaluator, double tolerance, double within_mm, JobContext& job,
>           Made& out) {
>   const double half = grid.half_diagonal();
>   const double far = 2.0 * grid.size;
>   eval::EvalOptions how;
>   how.gradient = true;
>   how.within_mm = within_mm;
>   const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
>   std::vector<Seeker> seekers(cells.size());
>   std::vector<std::uint8_t> kept(cells.size(), 0);
>   std::vector<Witness> found(cells.size());
>   for (std::size_t n = 0; n < cells.size(); ++n) {
>     seekers[n].cell = n;
>     seekers[n].at = grid.middle(cells[n]);
>   }
>   std::vector<std::size_t> active(cells.size());
>   for (std::size_t n = 0; n < active.size(); ++n) active[n] = n;
>   std::vector<Vec3> points;
>   std::vector<eval::Sample> samples;
>   const auto keep = [&](Seeker& s, double bound) {
>     Witness& w = found[s.cell];
>     w.point = s.point;
>     w.normal = s.got.gradient;
>     w.patch = s.got.patch;
>     w.named = s.got.patch;
>     w.bound = bound;
>     w.status = s.got.status;
>     w.cell = cells[s.cell];
>     w.footprint = half + norm(s.point - grid.middle(cells[s.cell]));
>     kept[s.cell] = 1;
>     s.step = Step::Done;
>   };
>   while (!active.empty()) {
>     if (job.cancelled()) return false;
>     points.resize(active.size());
>     samples.resize(active.size());
>     for (std::size_t k = 0; k < active.size(); ++k) points[k] = seekers[active[k]].at;
>     for (std::size_t at = 0; at < points.size(); at += batch) {
>       const std::size_t count = std::min(batch, points.size() - at);
>       evaluator.eval(std::span<const Vec3>(points).subspan(at, count), how,
>                      std::span<eval::Sample>(samples).subspan(at, count));
>     }
>     out.asked += points.size();
>     for (std::size_t k = 0; k < active.size(); ++k) {
>       Seeker& s = seekers[active[k]];
>       const eval::Sample& a = samples[k];
>       switch (s.step) {
>         case Step::Move: {
>           const double length = norm(a.gradient);
>           const bool known = a.status != eval::Status::Unknown && std::isfinite(a.error_bound);
>           if (!known || !(length > 0.5) || !std::isfinite(a.value)) {
>             s.step = Step::Done;  // nothing to go by: the cell stays open
>             break;
>           }
>           if (std::abs(a.value) <= tolerance) {
>             s.point = s.at;
>             s.got = a;
>             if (a.status == eval::Status::Certified &&
>                 std::abs(a.value) + a.error_bound <= tolerance) {
>               keep(s, std::abs(a.value) + a.error_bound);
>               break;
>             }
>             // The field does not certify the place. Two points beside it have to.
>             s.at = s.point + tolerance * a.gradient;
>             s.step = Step::Outside;
>             break;
>           }
>           s.at = s.at - a.value * a.gradient;
>           ++s.moves;
>           if (s.moves > kMostMoves || norm(s.at - grid.middle(cells[s.cell])) > far) {
>             s.step = Step::Done;
>           }
>           break;
>         }
>         case Step::Outside:
>           if (a.value > a.error_bound) {
>             s.at = s.point - tolerance * s.got.gradient;
>             s.step = Step::Inside;
>           } else {
>             s.step = Step::Done;
>           }
>           break;
>         case Step::Inside:
>           if (a.value < -a.error_bound) {
>             keep(s, tolerance);
>           } else {
>             s.step = Step::Done;
>           }
>           break;
>         case Step::Done:
>           break;
>       }
>     }
>     std::size_t left = 0;
>     for (std::size_t n : active) {
>       if (seekers[n].step != Step::Done) active[left++] = n;
>     }
>     active.resize(left);
>   }
>   for (std::size_t n = 0; n < cells.size(); ++n) {
>     if (kept[n] != 0) {
>       out.points.push_back(found[n]);
>     } else {
>       out.open.push_back(cells[n]);
>     }
>   }
>   return true;
> }
>
> // ------------------------------------------------------------------ the ends of the pieces
>
> constexpr int kRim = 8;       // places on the rim of a disc where the field is asked
> constexpr int kHalvings = 5;  // of the stretch between the point and a place beyond an end
> // Under this sine of the angle between them, two faces are one smooth surface: no end.
> constexpr double kSmooth = 0.05;
> // Two ends whose directions are less than 20 degrees apart (this cosine) are one end.
> constexpr double kOneEnd = 0.94;
> // A normal less than 15 degrees (this cosine) from another is the same one.
> constexpr double kSameWay = 0.966;
>
> struct BlockHash {
>   std::size_t operator()(const Cell& c) const noexcept {
>     constexpr std::uint64_t mix = 0x9E3779B97F4A7C15ULL;
>     std::uint64_t h = static_cast<std::uint32_t>(c.i);
>     h = (h * mix) ^ static_cast<std::uint32_t>(c.j);
>     h = (h * mix) ^ static_cast<std::uint32_t>(c.k);
>     return static_cast<std::size_t>((h * mix) >> 20);
>   }
> };
>
> // The block of two cells a side that a cell is in.
> Cell block_of(const Cell& c) { return {c.i >> 1, c.j >> 1, c.k >> 1}; }
>
> // One entry per witness. 1: a witness of another face is near, in its own block or in one of the
> // 26 blocks around it. Only such a witness is asked for the ends of its piece: the field is not
> // asked about the others, which are most of them. The face is the one the field named when the
> // witness was made, not the one a witness on an edge took later: so the answer is the same for
> // a cache from nothing and for one that kept some of its witnesses over an edit.
> std::vector<std::uint8_t> near_another_face(const std::vector<Witness>& points) {
>   struct Faces {
>     eval::PatchId one;
>     bool more = false;
>   };
>   std::unordered_map<Cell, Faces, BlockHash> blocks;
>   blocks.reserve(points.size() / 2 + 1);
>   for (const Witness& w : points) {
>     const auto [it, added] = blocks.try_emplace(block_of(w.cell), Faces{w.named, false});
>     if (!added && it->second.one != w.named) it->second.more = true;
>   }
>   std::unordered_map<Cell, std::uint8_t, BlockHash> near;
>   near.reserve(blocks.size());
>   for (const auto& [block, faces] : blocks) {
>     bool other = faces.more;
>     for (int a = -1; a <= 1 && !other; ++a) {
>       for (int b = -1; b <= 1 && !other; ++b) {
>         for (int d = -1; d <= 1 && !other; ++d) {
>           const auto it = blocks.find(Cell{block.i + a, block.j + b, block.k + d});
>           other = it != blocks.end() && (it->second.more || it->second.one != faces.one);
>         }
>       }
>     }
>     near.emplace(block, other ? std::uint8_t{1} : std::uint8_t{0});
>   }
>   std::vector<std::uint8_t> out(points.size());
>   for (std::size_t n = 0; n < points.size(); ++n) out[n] = near.at(block_of(points[n].cell));
>   return out;
> }
>
> struct Finder {
>   std::size_t which = 0;  // of the witnesses that are looked at
>   Vec3 way;               // from the point, in the plane of its disc, of unit length
>   double lo = 0.0;        // this far the way is on the piece
>   double hi = 0.0;        // here it is beyond an end
>   eval::Sample got;       // the field's answer at hi
> };
>
> Vec3 unit(const Vec3& v) { return v / norm(v); }
>
> // True when the field's answer at a place in the plane of a disc is not of the witness's piece:
> // it names another face, or the surface nearest to the place faces another way by more than 60
> // degrees (beyond a sharp edge the nearest face can still be the witness's own).
> bool beyond(const Witness& w, const Vec3& normal, const eval::Sample& s) {
>   if (s.status == eval::Status::Unknown || !std::isfinite(s.value)) return false;
>   const double length = norm(s.gradient);
>   if (!(length > 0.5) || !(norm(w.normal) > 0.5)) return false;
>   if (!s.patch.none() && s.patch != w.patch) return true;
>   return dot(s.gradient, normal) < 0.5 * length;
> }
>
> // The line at which the piece ends, from the field's answer just beyond it. Between the line and
> // that place the field in the plane of the disc is taken to be straight, which it is where the
> // other face is flat or the edge is straight. False: the two faces meet smoothly, or the line
> // lies outside the disc: no end.
> bool end_of(const Witness& w, const Vec3& normal, const Finder& f, End& out) {
>   const Vec3 g = unit(f.got.gradient);
>   const Vec3 flat = g - dot(g, normal) * normal;  // the part of the gradient in the plane
>   const double slope = norm(flat);
>   if (!(slope > kSmooth)) return false;
>   // The field grows along `flat`. Where it would be zero in the plane is the line.
>   Vec3 along = flat / slope;
>   double share = dot(f.way, along);
>   // A way that runs along the line cannot say on which side of it the piece lies. Another way,
>   // across the line, finds the same end and can.
>   if (std::abs(share) <= 0.2) return false;
>   double at = f.hi * share - f.got.value / slope;
>   // The line is looked at from the piece: `along` points to what lies beyond it, as the way that
>   // was searched does.
>   if (share < 0.0) {
>     along = -along;
>     share = -share;
>     at = -at;
>   }
>   // On the way that was searched the end lies between lo and hi.
>   const double met = at / share;
>   const double slack = f.hi - f.lo;
>   if (met < f.lo - slack || met > f.hi + slack) at = 0.5 * (f.lo + f.hi) * share;
>   if (!(at < w.footprint)) return false;
>   out.along = along;
>   out.at = std::max(at, 1e-9 * w.footprint);
>   return true;
> }
>
> // Of the lines that were found, the one or the two that cut away the most of the ways on which
> // the piece was left (`left`, of unit length). Of those that cut away as much: one line before
> // two, then the nearest. Two lines that run nearly the same way are one line.
> //
> // At a corner of a face this takes the two edges, and not a line through the corner between them.
> void choose(Witness& w, const std::vector<End>& found, const std::vector<Vec3>& left) {
>   w.ends = {};
>   w.ended = 0;
>   const auto cuts = [&](const End& e, const Vec3& way) {
>     return w.footprint * dot(way, e.along) > e.at;
>   };
>   const End* one = nullptr;
>   const End* two = nullptr;
>   int most = -1;
>   double nearest = 0.0;
>   for (std::size_t i = 0; i < found.size(); ++i) {
>     for (std::size_t j = i; j < found.size(); ++j) {
>       const End& a = found[i];
>       const End& b = found[j];
>       if (j != i && dot(a.along, b.along) >= kOneEnd) continue;
>       int count = 0;
>       for (const Vec3& way : left) count += cuts(a, way) || cuts(b, way);
>       const double at = j == i ? a.at : a.at + b.at;
>       const bool pair = j != i;
>       const bool better = count > most || (count == most && (two != nullptr) && !pair) ||
>                           (count == most && (two != nullptr) == pair && at < nearest);
>       if (!better) continue;
>       most = count;
>       nearest = at;
>       one = &a;
>       two = pair ? &b : nullptr;
>     }
>   }
>   if (one == nullptr) return;
>   if (two != nullptr && two->at < one->at) std::swap(one, two);
>   w.ends[0] = *one;
>   w.ended = 1;
>   if (two != nullptr) {
>     w.ends[1] = *two;
>     w.ended = 2;
>   }
> }
>
> bool usable(const eval::Sample& s) {
>   return s.status != eval::Status::Unknown && std::isfinite(s.value) && norm(s.gradient) > 0.5;
> }
>
> // Finds the ends of the pieces of the witnesses `which`, anew. Those of `plain` are only set
> // back to what they were made as: no end, and the field's own normal and face at the point.
> // `hair`: how far beside a point the field is asked for the face it lies on. False: cancelled.
> //
> // A witness on an edge needs care first. The field's gradient there can point between the two
> // faces, and a disc at a right angle to it would stand off both. So the field is asked a hair
> // inside the material and a hair outside: where it names a face that looks another way, the
> // witness takes that face and its normal, and its piece lies in that face.
> bool find_ends(std::vector<Witness>& points, const std::vector<std::size_t>& which,
>                const std::vector<std::size_t>& plain, const eval::Evaluator& evaluator,
>                double within_mm, double hair, JobContext& job, std::uint64_t& asked) {
>   eval::EvalOptions how;
>   how.gradient = true;
>   how.within_mm = within_mm;
>   const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
>   std::vector<Vec3> places;
>   std::vector<eval::Sample> samples;
>   const auto ask = [&] {
>     samples.resize(places.size());
>     for (std::size_t at = 0; at < places.size(); at += batch) {
>       const std::size_t count = std::min(batch, places.size() - at);
>       evaluator.eval(std::span<const Vec3>(places).subspan(at, count), how,
>                      std::span<eval::Sample>(samples).subspan(at, count));
>     }
>     asked += places.size();
>   };
>   if (which.empty() && plain.empty()) return true;
>   if (job.cancelled()) return false;
>   // As it was made: an earlier look may have turned it to a face.
>   places.clear();
>   for (const std::size_t n : which) places.push_back(points[n].point);
>   for (const std::size_t n : plain) places.push_back(points[n].point);
>   ask();
>   for (std::size_t n = 0; n < which.size() + plain.size(); ++n) {
>     Witness& w = points[n < which.size() ? which[n] : plain[n - which.size()]];
>     w.ends = {};
>     w.ended = 0;
>     w.normal = samples[n].gradient;
>     w.patch = samples[n].patch;
>   }
>   if (which.empty()) return true;
>   // A hair inside, and a hair outside.
>   if (job.cancelled()) return false;
>   places.clear();
>   for (const std::size_t n : which) {
>     const Witness& w = points[n];
>     places.push_back(w.point - hair * w.normal);
>     places.push_back(w.point + hair * w.normal);
>   }
>   ask();
>   for (std::size_t n = 0; n < which.size(); ++n) {
>     Witness& w = points[which[n]];
>     if (!(norm(w.normal) > 0.5)) continue;
>     const Vec3 was = unit(w.normal);
>     // Beside an edge the field names one face with its own normal. At the edge itself it may
>     // name one face and give the normal of the other, or a normal between the two.
>     const eval::PatchId named = w.patch;
>     for (int side = 0; side < 2; ++side) {
>       const eval::Sample& s = samples[2 * n + static_cast<std::size_t>(side)];
>       if (!usable(s) || s.patch.none()) continue;
>       const Vec3 normal = unit(s.gradient);
>       if (s.patch == named && dot(normal, was) >= kSameWay) continue;
>       // The witness takes that face only when its point lies on it: in the plane that touches
>       // the face where the hair's end is nearest to it. A point that lies on its own face a
>       // little beside an edge stays as it is, though a hair inside the other face is nearer.
>       const double off = (side == 0 ? hair : -hair) * dot(was, normal) + s.value;
>       if (std::abs(off) > 0.25 * hair) continue;
>       w.normal = normal;
>       w.patch = s.patch;
>       break;
>     }
>   }
>   if (job.cancelled()) return false;
>   std::vector<Vec3> normals(which.size());
>   places.clear();
>   places.reserve(which.size() * kRim);
>   for (std::size_t n = 0; n < which.size(); ++n) {
>     Witness& w = points[which[n]];
>     const Vec3 normal = norm(w.normal) > 0.5 ? unit(w.normal) : Vec3{0.0, 0.0, 1.0};
>     normals[n] = normal;
>     const Vec3 u =
>         unit(cross(normal, std::abs(normal.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0}));
>     const Vec3 v = cross(normal, u);
>     for (int k = 0; k < kRim; ++k) {
>       const double angle = 2.0 * std::numbers::pi * k / kRim;
>       places.push_back(w.point + w.footprint * (std::cos(angle) * u + std::sin(angle) * v));
>     }
>   }
>   ask();
>   std::vector<Finder> finders;
>   for (std::size_t n = 0; n < which.size(); ++n) {
>     const Witness& w = points[which[n]];
>     for (int k = 0; k < kRim; ++k) {
>       const std::size_t at = n * kRim + static_cast<std::size_t>(k);
>       if (!beyond(w, normals[n], samples[at])) continue;
>       finders.push_back({n, (places[at] - w.point) / w.footprint, 0.0, w.footprint, samples[at]});
>     }
>   }
>   for (int round = 0; round < kHalvings && !finders.empty(); ++round) {
>     if (job.cancelled()) return false;
>     places.resize(finders.size());
>     for (std::size_t n = 0; n < finders.size(); ++n) {
>       const Finder& f = finders[n];
>       places[n] = points[which[f.which]].point + 0.5 * (f.lo + f.hi) * f.way;
>     }
>     ask();
>     for (std::size_t n = 0; n < finders.size(); ++n) {
>       Finder& f = finders[n];
>       const double middle = 0.5 * (f.lo + f.hi);
>       if (beyond(points[which[f.which]], normals[f.which], samples[n])) {
>         f.hi = middle;
>         f.got = samples[n];
>       } else {
>         f.lo = middle;
>       }
>     }
>   }
>   // The finders of one witness follow each other.
>   std::vector<End> found;
>   std::vector<Vec3> left;
>   for (std::size_t a = 0; a < finders.size();) {
>     const std::size_t n = finders[a].which;
>     Witness& w = points[which[n]];
>     found.clear();
>     left.clear();
>     for (; a < finders.size() && finders[a].which == n; ++a) {
>       left.push_back(finders[a].way);
>       End e;
>       if (end_of(w, normals[n], finders[a], e)) found.push_back(e);
>     }
>     choose(w, found, left);
>   }
>   return true;
> }
>
> // Finds the ends of every witness that has a witness of another face near it.
> bool find_ends(std::vector<Witness>& points, const eval::Evaluator& evaluator, double within_mm,
>                double hair, JobContext& job, std::uint64_t& asked) {
>   const std::vector<std::uint8_t> near = near_another_face(points);
>   std::vector<std::size_t> which;
>   for (std::size_t n = 0; n < points.size(); ++n) {
>     if (near[n] != 0) which.push_back(n);
>   }
>   return find_ends(points, which, {}, evaluator, within_mm, hair, job, asked);
> }
>
> // How far beside a point the field is asked for the face it lies on.
> double hair_of(double tolerance) { return 4.0 * tolerance; }
>
> double far_from(const Vec3& p, const Box3& b) {
>   const Vec3 off{std::max({b.lo.x - p.x, 0.0, p.x - b.hi.x}),
>                  std::max({b.lo.y - p.y, 0.0, p.y - b.hi.y}),
>                  std::max({b.lo.z - p.z, 0.0, p.z - b.hi.z})};
>   return norm(off);
> }
>
> double tolerance_of(const WitnessOptions& options, double size) {
>   return options.tolerance > 0.0 && std::isfinite(options.tolerance) ? options.tolerance
>                                                                      : size / 64.0;
> }
>
> CellOptions cell_options(const WitnessOptions& options) {
>   CellOptions c;
>   c.size = options.spacing;
>   c.within_mm = options.within_mm;
>   c.most = options.most;
>   c.levels = options.levels;
>   return c;
> }
>
> }  // namespace
>
> WitnessCache witnesses(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const WitnessOptions& options, JobContext& job) {
>   WitnessCache out;
>   out.cells = surface_cells(program, evaluator, cell_options(options), job);
>   out.asked = out.cells.asked;
>   if (out.cells.cells.empty()) {
>     out.note = out.cells.note.empty() ? "the field has no surface" : out.cells.note;
>     return out;
>   }
>   out.tolerance = tolerance_of(options, out.cells.size);
>   Made made;
>   if (!make(out.cells.cells, out.cells, evaluator, out.tolerance, options.within_mm, job, made)) {
>     out = WitnessCache{};
>     out.note = "cancelled";
>     return out;
>   }
>   out.points = std::move(made.points);
>   out.open = std::move(made.open);
>   out.asked += made.asked;
>   if (options.pieces && !find_ends(out.points, evaluator, options.within_mm, hair_of(out.tolerance),
>                                    job, out.asked)) {
>     out = WitnessCache{};
>     out.note = "cancelled";
>   }
>   return out;
> }
>
> namespace {
>
> // A program as a set expression, with some of its pieces taken for nothing. Equal expressions get
> // equal numbers, in whichever of the two programs they stand.
> constexpr std::uint32_t kEmpty = 0;  // no point is in it
> constexpr std::uint32_t kAll = 1;    // every point is in it
> struct Shapes {
>   struct Key {
>     std::uint8_t op = 0;
>     std::uint32_t a = 0;
>     std::uint32_t b = 0;
>     double lo = 0.0;
>     double hi = 0.0;
>     friend auto operator<=>(const Key&, const Key&) = default;
>   };
>   std::map<Key, std::uint32_t> known;
>   std::uint32_t of(compile::Op op, std::uint32_t a, std::uint32_t b, const Interval& c) {
>     const Key key{static_cast<std::uint8_t>(op), a, b, c.lo(), c.hi()};
>     return known.try_emplace(key, static_cast<std::uint32_t>(known.size() + 2)).first->second;
>   }
>   // `piece`: for each leaf of the program the number it shares with the same leaf of the other
>   // program, or kNoPiece when the other has none like it.
>   std::uint32_t root(const compile::Program& program, const std::vector<std::uint32_t>& piece) {
>     std::vector<std::uint32_t> at(program.tape.size(), kEmpty);
>     for (std::size_t i = 0; i < program.tape.size(); ++i) {
>       const compile::Instr& in = program.tape[i];
>       switch (in.op) {
>         case compile::Op::Leaf:
>           at[i] = piece[in.a] == kNoPiece ? kEmpty : of(in.op, piece[in.a], 0, Interval(0.0));
>           break;
>         case compile::Op::Min:  // union
>           at[i] = at[in.a] == kAll || at[in.b] == kAll ? kAll
>                   : at[in.a] == kEmpty                 ? at[in.b]
>                   : at[in.b] == kEmpty                 ? at[in.a]
>                                        : of(in.op, at[in.a], at[in.b], Interval(0.0));
>           break;
>         case compile::Op::Max:  // intersection
>           at[i] = at[in.a] == kEmpty || at[in.b] == kEmpty ? kEmpty
>                   : at[in.a] == kAll                       ? at[in.b]
>                   : at[in.b] == kAll                       ? at[in.a]
>                                      : of(in.op, at[in.a], at[in.b], Interval(0.0));
>           break;
>         case compile::Op::Neg:
>           at[i] = at[in.a] == kEmpty ? kAll
>                   : at[in.a] == kAll ? kEmpty
>                                      : of(in.op, at[in.a], 0, Interval(0.0));
>           break;
>         default:  // an offset. Nothing else is written by the compiler
>           at[i] = of(in.op, at[in.a], 0, in.c);
>           break;
>       }
>     }
>     return at.empty() ? kEmpty : at.back();
>   }
>   static constexpr std::uint32_t kNoPiece = 0xffffffffU;
>   static constexpr std::uint32_t kChanged = 0xfffffffeU;  // while the boxes are listed
> };
>
> bool same_piece(const compile::Program& before, const compile::Leaf& a,
>                 const compile::Program& after, const compile::Leaf& b) {
>   if (!same(a, b)) return false;
>   if (a.kind != compile::LeafKind::FaceSet) return true;
>   return a.resource < before.face_sets.size() && b.resource < after.face_sets.size() &&
>          before.face_sets[a.resource] == after.face_sets[b.resource];
> }
>
> }  // namespace
>
> std::vector<Box3> dirty_boxes(const compile::Program& before, const compile::Program& after,
>                               double margin) {
>   std::vector<Box3> out;
>   const auto everything = [&] {
>     out.assign(1, grown(hull(before.bounds, after.bounds), margin));
>     return out;
>   };
>   // The pieces the two programs share. A piece is looked for at its own place first, which is
>   // where it stands when only sizes changed, and then among the pieces of its node.
>   std::vector<std::uint32_t> piece_before(before.leaves.size(), Shapes::kNoPiece);
>   std::vector<std::uint32_t> piece_after(after.leaves.size(), Shapes::kNoPiece);
>   std::multimap<std::pair<std::uint64_t, std::uint32_t>, std::uint32_t> by_node;
>   for (std::uint32_t i = 0; i < before.leaves.size(); ++i) {
>     if (i < after.leaves.size() && same_piece(before, before.leaves[i], after, after.leaves[i])) {
>       piece_before[i] = i;
>       piece_after[i] = i;
>     } else {
>       by_node.emplace(std::pair{before.leaves[i].source.v, before.leaves[i].instance}, i);
>     }
>   }
>   for (std::uint32_t j = 0; j < after.leaves.size(); ++j) {
>     if (piece_after[j] != Shapes::kNoPiece) continue;
>     const compile::Leaf& b = after.leaves[j];
>     const auto [first, last] = by_node.equal_range(std::pair{b.source.v, b.instance});
>     for (auto it = first; it != last; ++it) {
>       if (piece_before[it->second] != Shapes::kNoPiece) continue;
>       if (!same_piece(before, before.leaves[it->second], after, b)) continue;
>       piece_before[it->second] = it->second;
>       piece_after[j] = it->second;
>       break;
>     }
>   }
>   // A piece that only one of them has, or has differently, can change the shape inside its own
>   // box and nowhere else, as long as the two programs are the same expression once such pieces
>   // are taken for nothing: a union with nothing and a cut by nothing change no point. An offset
>   // carries a change beyond the box of its piece, so with one nothing is concluded.
>   bool lone = false;
>   for (std::uint32_t i = 0; i < before.leaves.size(); ++i) {
>     if (piece_before[i] != Shapes::kNoPiece) continue;
>     lone = true;
>     Box3 box = before.leaves[i].bounds;
>     if (i < after.leaves.size() && piece_after[i] == Shapes::kNoPiece) {
>       // The piece changed in place: one box for where it was and where it is.
>       box = hull(box, after.leaves[i].bounds);
>       piece_after[i] = Shapes::kChanged;
>     }
>     if (!box.is_finite()) return everything();
>     out.push_back(grown(box, margin));
>   }
>   for (std::uint32_t j = 0; j < after.leaves.size(); ++j) {
>     if (piece_after[j] == Shapes::kChanged) {
>       piece_after[j] = Shapes::kNoPiece;
>       continue;
>     }
>     if (piece_after[j] != Shapes::kNoPiece) continue;
>     lone = true;
>     if (!after.leaves[j].bounds.is_finite()) return everything();
>     out.push_back(grown(after.leaves[j].bounds, margin));
>   }
>   for (const compile::Program* p : {&before, &after}) {
>     for (const compile::Instr& in : p->tape) {
>       const bool plain = in.op == compile::Op::Leaf || in.op == compile::Op::Min ||
>                          in.op == compile::Op::Max || in.op == compile::Op::Neg;
>       if (in.op == compile::Op::MinRange || in.op == compile::Op::MaxRange) return everything();
>       if (lone && !plain) return everything();
>     }
>   }
>   Shapes shapes;
>   if (shapes.root(before, piece_before) != shapes.root(after, piece_after)) return everything();
>   return out;
> }
>
> Refilled refill(WitnessCache& cache, const compile::Program& program,
>                 const eval::Evaluator& evaluator, std::span<const Box3> dirty,
>                 const WitnessOptions& options, JobContext& job) {
>   Refilled out;
>   if (dirty.empty()) {
>     out.done = true;
>     return out;
>   }
>   SurfaceCells cells = cache.cells;
>   const std::uint64_t asked_before = cells.asked;
>   std::vector<Cell> again;
>   if (!view::refill(cells, program, evaluator, dirty, cell_options(options), job, &again)) {
>     return out;
>   }
>   Made made;
>   if (!make(again, cells, evaluator, cache.tolerance, options.within_mm, job, made)) return out;
>   const auto touched = [&](const Cell& c) {
>     const Box3 box = cells.box(c);
>     for (const Box3& d : dirty) {
>       if (touch(box, d)) return true;
>     }
>     return false;
>   };
>   // What a witness was before: kept with no other face near, kept with one near, or made anew.
>   enum class Was : std::uint8_t { Alone, Near, New };
>   struct Held {
>     Witness witness;
>     Was was = Was::New;
>   };
>   const std::vector<std::uint8_t> near_before = near_another_face(cache.points);
>   std::vector<Held> held;
>   held.reserve(cache.points.size() + made.points.size());
>   for (std::size_t n = 0; n < cache.points.size(); ++n) {
>     if (touched(cache.points[n].cell)) {
>       ++out.dropped;
>     } else {
>       held.push_back({cache.points[n], near_before[n] != 0 ? Was::Near : Was::Alone});
>     }
>   }
>   std::vector<Cell> open;
>   for (const Cell& c : cache.open) {
>     if (!touched(c)) open.push_back(c);
>   }
>   for (const Witness& w : made.points) held.push_back({w, Was::New});
>   open.insert(open.end(), made.open.begin(), made.open.end());
>   std::sort(held.begin(), held.end(),
>             [](const Held& a, const Held& b) { return a.witness.cell < b.witness.cell; });
>   std::sort(open.begin(), open.end());
>   std::vector<Witness> points(held.size());
>   for (std::size_t n = 0; n < held.size(); ++n) points[n] = held[n].witness;
>   // The ends of the pieces, so that the cache is the one a new start would give. A kept witness
>   // keeps its ends when the field around it is as it was: its disc reaches no dirty box, and it
>   // had another face near it before as it has now.
>   const std::vector<std::uint8_t> near = near_another_face(points);
>   std::vector<std::size_t> which;
>   std::vector<std::size_t> plain;  // no other face is near any more
>   for (std::size_t n = 0; n < points.size(); ++n) {
>     const Witness& w = points[n];
>     if (near[n] == 0) {
>       if (held[n].was == Was::Near) plain.push_back(n);
>       continue;
>     }
>     bool anew = held[n].was != Was::Near;
>     for (std::size_t d = 0; d < dirty.size() && !anew; ++d) {
>       anew = far_from(w.point, dirty[d]) <= w.footprint;
>     }
>     if (anew) which.push_back(n);
>   }
>   std::uint64_t asked_for_ends = 0;
>   if (options.pieces && !find_ends(points, which, plain, evaluator, options.within_mm,
>                                    hair_of(cache.tolerance), job, asked_for_ends)) {
>     return out;
>   }
>   out.made = made.points.size();
>   out.cells = again.size();
>   out.asked = cells.asked - asked_before + made.asked + asked_for_ends;
>   cache.cells = std::move(cells);
>   cache.points = std::move(points);
>   cache.open = std::move(open);
>   cache.asked += out.asked;
>   out.done = true;
>   return out;
> }
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[BlockHash]] - `contains` [EXTRACTED]
- [[Finder_1]] - `contains` [EXTRACTED]
- [[Made]] - `contains` [EXTRACTED]
- [[Numbers_3]] - `imports` [EXTRACTED]
- [[Seeker]] - `contains` [EXTRACTED]
- [[Shapes]] - `contains` [EXTRACTED]
- [[Step_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[beyond()_1]] - `contains` [EXTRACTED]
- [[block_of()]] - `contains` [EXTRACTED]
- [[cell_options()]] - `contains` [EXTRACTED]
- [[choose()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dirty_boxes()]] - `contains` [EXTRACTED]
- [[end_of()]] - `contains` [EXTRACTED]
- [[far_from()]] - `contains` [EXTRACTED]
- [[find_ends()]] - `contains` [EXTRACTED]
- [[grown()_3]] - `contains` [EXTRACTED]
- [[hair_of()]] - `contains` [EXTRACTED]
- [[make()]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[near_another_face()]] - `contains` [EXTRACTED]
- [[refill()_1]] - `contains` [EXTRACTED]
- [[same()_4]] - `contains` [EXTRACTED]
- [[same_piece()]] - `contains` [EXTRACTED]
- [[tolerance_of()]] - `contains` [EXTRACTED]
- [[unit()_6]] - `contains` [EXTRACTED]
- [[unordered_map_8]] - `imports` [EXTRACTED]
- [[usable()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]
- [[witnesses()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246