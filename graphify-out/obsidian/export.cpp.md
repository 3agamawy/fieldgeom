---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# export.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/export.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp) · 687 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (687 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/mesh/export.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <cstring>
> #include <map>
> #include <numbers>
> #include <span>
> #include <unordered_map>
> #include <utility>
>
> #include "fieldgeom/query/curvature.h"
> #include "fieldgeom/view/cells.h"
>
> namespace fg::mesh {
> namespace {
>
> // A grid point or a cell as one number: 21 bits a coordinate, enough for the cells the options
> // allow.
> constexpr std::int32_t kShift = 1 << 20;
> std::uint64_t key(std::int32_t i, std::int32_t j, std::int32_t k) {
>   const auto part = [](std::int32_t v) {
>     return static_cast<std::uint64_t>(static_cast<std::int64_t>(v) + kShift) & 0x1fffffULL;
>   };
>   return (part(i) << 42) | (part(j) << 21) | part(k);
> }
>
> // The sine of one degree: two faces whose normals differ by less meet in nearly one plane.
> constexpr double kNearlyOnePlane = 0.0175;
>
> void ask(const eval::Evaluator& evaluator, std::span<const Vec3> points, bool gradient,
>          double within, std::vector<eval::Sample>& out, std::uint64_t& asked) {
>   out.resize(points.size());
>   eval::EvalOptions how;
>   how.gradient = gradient;
>   how.within_mm = within;
>   const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
>   for (std::size_t at = 0; at < points.size(); at += batch) {
>     const std::size_t count = std::min(batch, points.size() - at);
>     evaluator.eval(points.subspan(at, count), how, std::span<eval::Sample>(out).subspan(at, count));
>   }
>   asked += points.size();
> }
>
> struct Plane {
>   Vec3 p;
>   Vec3 n;
> };
>
> // The point nearest to x that lies on all the planes, or as near to all of them as can be. Planes
> // that say the same thing twice (two faces that meet smoothly) count once.
> Vec3 onto(const Vec3& x, std::span<const Plane> planes) {
>   constexpr std::size_t kMost = 4;
>   const std::size_t m = std::min(planes.size(), kMost);
>   double gram[kMost][kMost] = {};
>   double r[kMost] = {};
>   for (std::size_t i = 0; i < m; ++i) {
>     r[i] = dot(planes[i].n, planes[i].p - x);
>     for (std::size_t j = 0; j < m; ++j) gram[i][j] = dot(planes[i].n, planes[j].n);
>   }
>   // Elimination with the largest diagonal first. A plane that the ones before it already fix is
>   // left out: its diagonal has gone to nothing.
>   double y[kMost] = {};
>   std::size_t order[kMost] = {0, 1, 2, 3};
>   bool used[kMost] = {};
>   std::size_t rank = 0;
>   double rows[kMost][kMost + 1] = {};
>   for (std::size_t i = 0; i < m; ++i) {
>     for (std::size_t j = 0; j < m; ++j) rows[i][j] = gram[i][j];
>     rows[i][kMost] = r[i];
>   }
>   for (std::size_t step = 0; step < m; ++step) {
>     std::size_t best = m;
>     for (std::size_t i = 0; i < m; ++i) {
>       if (!used[i] && (best == m || rows[i][i] > rows[best][best])) best = i;
>     }
>     if (best == m || !(rows[best][best] > 1e-9)) break;
>     used[best] = true;
>     order[rank++] = best;
>     for (std::size_t i = 0; i < m; ++i) {
>       if (i == best) continue;
>       const double f = rows[i][best] / rows[best][best];
>       if (f == 0.0) continue;
>       for (std::size_t j = 0; j < m; ++j) rows[i][j] -= f * rows[best][j];
>       rows[i][kMost] -= f * rows[best][kMost];
>     }
>   }
>   Vec3 out = x;
>   for (std::size_t s = 0; s < rank; ++s) {
>     const std::size_t i = order[s];
>     y[i] = rows[i][kMost] / rows[i][i];
>     out = out + y[i] * planes[i].n;
>   }
>   return out;
> }
>
> struct Crossing {
>   Vec3 point;
>   Vec3 normal;  // the field's gradient: out of the material
>   PatchId patch;
> };
>
> struct CellWork {
>   std::int32_t i = 0, j = 0, k = 0;
>   std::vector<std::uint32_t> crossings;
>   std::uint32_t point = 0;
> };
>
> }  // namespace
>
> ExportMesh export_mesh(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const ExportOptions& options, JobContext& job) {
>   ExportMesh out;
>   const Box3& bounds = program.bounds;
>   const Vec3 extent = bounds.hi - bounds.lo;
>   const double longest = std::max({extent.x, extent.y, extent.z});
>   if (program.tape.empty() || !std::isfinite(longest) || !(longest > 0.0)) {
>     out.note = "the shape has no end or no size: there is no grid for it";
>     return out;
>   }
>   view::CellOptions cells_how;
>   cells_how.size = options.cell > 0.0 ? options.cell : longest / 96.0;
>   cells_how.within_mm = options.within_mm;
>   cells_how.most = options.most;
>   job.report("cells", 0.0);
>   const view::SurfaceCells cells = view::surface_cells(program, evaluator, cells_how, job);
>   out.asked = cells.asked;
>   out.cell = cells.size;
>   if (cells.limited || !cells.note.empty() || cells.cells.empty()) {
>     out.note = cells.note.empty() ? "the surface passes through no cell" : cells.note;
>     return out;
>   }
>   const double h = cells.size;
>   const auto place = [&](std::int32_t i, std::int32_t j, std::int32_t k) {
>     return Vec3{i * h, j * h, k * h};
>   };
>
>   // ---- the sign at every grid point of a cell the surface may pass through
>   std::unordered_map<std::uint64_t, std::uint32_t> corner_of;
>   std::vector<std::array<std::int32_t, 3>> corners;
>   std::vector<Vec3> corner_points;
>   corner_of.reserve(cells.cells.size() * 2);
>   for (const view::Cell& c : cells.cells) {
>     for (int d = 0; d < 8; ++d) {
>       const std::int32_t i = c.i + (d & 1);
>       const std::int32_t j = c.j + ((d >> 1) & 1);
>       const std::int32_t k = c.k + ((d >> 2) & 1);
>       if (corner_of.try_emplace(key(i, j, k), static_cast<std::uint32_t>(corners.size())).second) {
>         corners.push_back({i, j, k});
>         corner_points.push_back(place(i, j, k));
>       }
>     }
>   }
>   job.report("signs", 0.2);
>   std::vector<eval::Sample> at_corner;
>   ask(evaluator, corner_points, false, options.within_mm, at_corner, out.asked);
>   if (job.cancelled()) {
>     out.note = "cancelled";
>     return out;
>   }
>   std::vector<std::uint8_t> inside(corners.size());
>   for (std::size_t c = 0; c < corners.size(); ++c) {
>     const eval::Sample& s = at_corner[c];
>     inside[c] = s.value < 0.0 ? 1 : 0;
>     if (s.status == eval::Status::Unknown || !(std::abs(s.value) > s.error_bound)) ++out.uncertain;
>   }
>
>   // ---- the grid lines between two signs, and where the surface crosses each
>   struct Line {
>     std::uint32_t from = 0;  // the grid point with the lower coordinate
>     std::uint32_t to = 0;
>     std::uint8_t axis = 0;
>   };
>   std::vector<Line> lines;
>   for (std::uint32_t c = 0; c < corners.size(); ++c) {
>     for (std::uint8_t axis = 0; axis < 3; ++axis) {
>       std::array<std::int32_t, 3> next = corners[c];
>       ++next[axis];
>       const auto found = corner_of.find(key(next[0], next[1], next[2]));
>       if (found != corner_of.end() && inside[c] != inside[found->second]) {
>         lines.push_back({c, found->second, axis});
>       }
>     }
>   }
>   // The false position rule, with the side that stays halved (Illinois): the field is close to
>   // a straight line near the surface, so a few rounds reach the last digits.
>   struct Bracket {
>     double lo = 0.0, hi = 1.0;  // along the line, from `from` to `to`
>     double flo = 0.0, fhi = 0.0;
>     double t = 0.5;
>     int last = 0;  // which end moved last: -1 lo, +1 hi
>     bool done = false;
>   };
>   std::vector<Bracket> brackets(lines.size());
>   for (std::size_t l = 0; l < lines.size(); ++l) {
>     brackets[l].flo = at_corner[lines[l].from].value;
>     brackets[l].fhi = at_corner[lines[l].to].value;
>   }
>   const double close = 1e-13 * (1.0 + norm(bounds.lo) + norm(bounds.hi));
>   std::vector<Vec3> probe;
>   std::vector<std::uint32_t> probe_line;
>   std::vector<eval::Sample> probed;
>   job.report("crossings", 0.4);
>   for (int round = 0; round < 48; ++round) {
>     probe.clear();
>     probe_line.clear();
>     for (std::uint32_t l = 0; l < lines.size(); ++l) {
>       Bracket& b = brackets[l];
>       if (b.done) continue;
>       const double span = b.fhi - b.flo;
>       double t = span != 0.0 && std::isfinite(span) ? b.lo - b.flo * (b.hi - b.lo) / span
>                                                     : 0.5 * (b.lo + b.hi);
>       // Every fourth round halves, so that a field that only gives bounds still closes in.
>       if (!(t > b.lo && t < b.hi) || round % 4 == 3) t = 0.5 * (b.lo + b.hi);
>       b.t = t;
>       probe.push_back(corner_points[lines[l].from] +
>                       t * (corner_points[lines[l].to] - corner_points[lines[l].from]));
>       probe_line.push_back(l);
>     }
>     if (probe.empty()) break;
>     ask(evaluator, probe, false, options.within_mm, probed, out.asked);
>     if (job.cancelled()) {
>       out.note = "cancelled";
>       return out;
>     }
>     for (std::size_t q = 0; q < probe.size(); ++q) {
>       Bracket& b = brackets[probe_line[q]];
>       const double f = probed[q].value;
>       // The end that has the sign of f moves to t. `flo` and `fhi` keep the signs of the two
>       // grid points, whichever of them is inside.
>       const bool like_lo = (f < 0.0) == (b.flo < 0.0);
>       if (like_lo) {
>         b.lo = b.t;
>         b.flo = f;
>         if (b.last == -1) b.fhi *= 0.5;
>         b.last = -1;
>       } else {
>         b.hi = b.t;
>         b.fhi = f;
>         if (b.last == 1) b.flo *= 0.5;
>         b.last = 1;
>       }
>       if (std::abs(f) <= close || (b.hi - b.lo) * h <= close) b.done = true;
>     }
>   }
>   probe.resize(lines.size());
>   for (std::size_t l = 0; l < lines.size(); ++l) {
>     const Bracket& b = brackets[l];
>     const double t = b.done ? b.t : 0.5 * (b.lo + b.hi);
>     probe[l] = corner_points[lines[l].from] +
>                t * (corner_points[lines[l].to] - corner_points[lines[l].from]);
>   }
>   ask(evaluator, probe, true, options.within_mm, probed, out.asked);
>   std::vector<Crossing> crossings(lines.size());
>   for (std::size_t l = 0; l < lines.size(); ++l) {
>     crossings[l] = {probe[l], probed[l].gradient, probed[l].patch};
>   }
>
>   // ---- the cells around every such line
>   std::unordered_map<std::uint64_t, std::uint32_t> cell_of;
>   std::vector<CellWork> work;
>   const auto cell_at = [&](std::int32_t i, std::int32_t j, std::int32_t k) {
>     const auto [it, added] =
>         cell_of.try_emplace(key(i, j, k), static_cast<std::uint32_t>(work.size()));
>     if (added) {
>       work.emplace_back();
>       work.back().i = i;
>       work.back().j = j;
>       work.back().k = k;
>     }
>     return it->second;
>   };
>   // The four cells round a line, counter-clockwise seen from the end with the higher coordinate.
>   std::vector<std::array<std::uint32_t, 4>> round_line(lines.size());
>   for (std::uint32_t l = 0; l < lines.size(); ++l) {
>     const std::array<std::int32_t, 3>& a = corners[lines[l].from];
>     const int u = (lines[l].axis + 1) % 3;
>     const int v = (lines[l].axis + 2) % 3;
>     const int du[4] = {-1, 0, 0, -1};
>     const int dv[4] = {-1, -1, 0, 0};
>     for (int q = 0; q < 4; ++q) {
>       std::array<std::int32_t, 3> c = a;
>       c[u] += du[q];
>       c[v] += dv[q];
>       const std::uint32_t cell = cell_at(c[0], c[1], c[2]);
>       work[cell].crossings.push_back(l);
>       round_line[l][q] = cell;
>     }
>   }
>
>   // ---- one corner a cell
>   job.report("corners", 0.7);
>   std::map<std::uint64_t, query::FaceGeometry> geometry;  // by the record's bits
>   const auto face_of = [&](PatchId patch) -> const query::FaceGeometry& {
>     const auto found = geometry.find(patch.bits);
>     if (found != geometry.end()) return found->second;
>     return geometry.emplace(patch.bits, query::face_geometry(program, patch)).first->second;
>   };
>   struct Pending {
>     std::uint32_t point = 0;
>     Vec3 plain;  // the corner from the planes of the crossings alone
>     Vec3 mean;   // of the cell's crossings
>     std::uint8_t count = 0;
>     PatchId patch[4];
>     Vec3 crossing_normal[4];
>     Vec3 own_normal[4];
>   };
>   std::vector<Pending> pending;
>   pending.reserve(work.size());
>   out.points.reserve(work.size());
>   out.meets.reserve(work.size());
>   out.refined.reserve(work.size());
>   for (CellWork& cell : work) {
>     // The records among the crossings, each with the mean of its crossings.
>     struct Seen {
>       PatchId patch;
>       Vec3 sum_point;
>       Vec3 sum_normal;
>       std::uint32_t count = 0;
>     };
>     std::vector<Seen> seen;
>     Vec3 mean;
>     for (const std::uint32_t l : cell.crossings) {
>       const Crossing& x = crossings[l];
>       mean = mean + x.point;
>       auto it = std::find_if(seen.begin(), seen.end(),
>                              [&](const Seen& s) { return s.patch.bits == x.patch.bits; });
>       if (it == seen.end()) {
>         seen.push_back({x.patch, {}, {}, 0});
>         it = seen.end() - 1;
>       }
>       it->sum_point = it->sum_point + x.point;
>       it->sum_normal = it->sum_normal + x.normal;
>       ++it->count;
>     }
>     mean = mean / static_cast<double>(cell.crossings.size());
>     // The faces with the most crossings first, and the same order on every computer.
>     std::sort(seen.begin(), seen.end(), [](const Seen& a, const Seen& b) {
>       return a.count != b.count ? a.count > b.count : a.patch.bits < b.patch.bits;
>     });
>     if (seen.size() > 4) seen.resize(4);
>     // Two sheets in one cell: normals of one record, or of two, that point against each other.
>     for (std::size_t a = 0; a < seen.size(); ++a) {
>       for (std::size_t b = a + 1; b < seen.size(); ++b) {
>         const double la = norm(seen[a].sum_normal);
>         const double lb = norm(seen[b].sum_normal);
>         if (la > 0.0 && lb > 0.0 && dot(seen[a].sum_normal, seen[b].sum_normal) < -0.9 * la * lb) {
>           ++out.thin;
>           a = seen.size();
>           break;
>         }
>       }
>     }
>
>     // First from the crossings alone: the planes through them, once.
>     std::vector<Plane> planes(seen.size());
>     std::vector<Vec3> crossing_normal(seen.size());
>     for (std::size_t s = 0; s < seen.size(); ++s) {
>       crossing_normal[s] = seen[s].sum_normal / std::max(norm(seen[s].sum_normal), 1e-300);
>       planes[s] = {seen[s].sum_point / static_cast<double>(seen[s].count), crossing_normal[s]};
>     }
>     const double held = 1.5 * h;  // a corner stays this near to its cell's crossings
>     Vec3 plain = onto(mean, planes);
>     if (!is_finite(plain) || norm(plain - mean) > held) {
>       plain = onto(mean, std::span<const Plane>(planes.data(), 1));
>     }
>     // Then on the faces' own surfaces, step by step, where every face has one.
>     Vec3 x = mean;
>     bool refined = true;
>     std::vector<Vec3> own_normal = crossing_normal;  // of each face at the corner, out of it
>     for (int step = 0; step < 40 && refined; ++step) {
>       for (std::size_t s = 0; s < seen.size() && refined; ++s) {
>         const query::FaceGeometry& face = face_of(seen[s].patch);
>         const query::FaceFoot foot = face.found ? query::foot(program, face, x) : query::FaceFoot{};
>         if (!foot.found || norm(foot.point - mean) > 4.0 * held) {
>           refined = false;  // no surface of its own, or its nearest place is elsewhere
>           break;
>         }
>         planes[s] = {foot.point, foot.normal};
>         own_normal[s] =
>             dot(foot.normal, crossing_normal[s]) < 0.0 ? -1.0 * foot.normal : foot.normal;
>       }
>       if (!refined) break;
>       const Vec3 next = onto(x, planes);
>       const double moved = norm(next - x);
>       x = next;
>       if (moved <= close) break;
>       if (step == 39) refined = false;
>     }
>     if (refined && (!is_finite(x) || norm(x - mean) > held)) refined = false;
>     // Is the corner on every one of the faces? Two faces that run into each other smoothly (a
>     // wall and the round at its end) have no line where their tangent planes cross, and the
>     // steps above end on one of them only. Then the place where the record changes is looked
>     // for on the surface itself, between a crossing of the one face and a crossing of the other.
>     bool on_all = refined;
>     for (std::size_t s = 0; s < seen.size() && on_all; ++s) {
>       on_all = norm(x - planes[s].p) <= 1e-8 * (1.0 + norm(x));
>     }
>     // Two faces that meet in nearly one plane (within a degree) are looked for in the same way,
>     // also when the steps ended on both: their tangent planes cross in a line that a breath
>     // moves, and a corner a little off the seam would show an angle that is not there.
>     const bool nearly_one_plane = refined && seen.size() == 2 &&
>                                   dot(own_normal[0], own_normal[1]) > 0.0 &&
>                                   norm(cross(own_normal[0], own_normal[1])) < kNearlyOnePlane;
>     const Vec3 stepped = x;
>     const std::vector<Vec3> stepped_normal = own_normal;
>     const bool stepped_on_all = on_all;
>     if (refined && seen.size() == 2 && (!on_all || nearly_one_plane)) {
>       const auto settle = [&](Vec3 at, PatchId& patch) {
>         for (int i = 0; i < 3; ++i) {
>           const eval::Detail d = eval::evaluate(program, at);
>           ++out.asked;
>           patch = d.sample.patch;
>           if (d.sample.status == eval::Status::Unknown || i == 2) break;
>           at = at - d.sample.value * d.sample.gradient;
>         }
>         return at;
>       };
>       PatchId pa;
>       PatchId pb;
>       Vec3 a = settle(seen[0].sum_point / static_cast<double>(seen[0].count), pa);
>       Vec3 b = settle(seen[1].sum_point / static_cast<double>(seen[1].count), pb);
>       bool ok = pa.bits == seen[0].patch.bits && pb.bits == seen[1].patch.bits;
>       for (int i = 0; i < 48 && ok && norm(a - b) > 1e-10 * (1.0 + norm(a)); ++i) {
>         PatchId pm;
>         const Vec3 m = settle(0.5 * (a + b), pm);
>         if (pm.bits == pa.bits) {
>           a = m;
>         } else if (pm.bits == pb.bits) {
>           b = m;
>         } else {
>           ok = false;  // a third face lies between the two
>         }
>       }
>       refined = false;
>       if (ok && norm(0.5 * (a + b) - mean) <= held) {
>         x = 0.5 * (a + b);
>         refined = true;
>         for (std::size_t s = 0; s < 2 && refined; ++s) {
>           const query::FaceGeometry& face = face_of(seen[s].patch);
>           const query::FaceFoot foot = query::foot(program, face, x);
>           if (!foot.found || norm(foot.point - x) > 1e-7 * (1.0 + norm(x))) {
>             refined = false;
>             break;
>           }
>           own_normal[s] =
>               dot(foot.normal, crossing_normal[s]) < 0.0 ? -1.0 * foot.normal : foot.normal;
>         }
>       }
>       if (!refined && stepped_on_all) {
>         // No seam found: the corner the steps gave lies on both faces, and stays.
>         x = stepped;
>         own_normal = stepped_normal;
>         refined = true;
>       }
>     } else if (refined && !on_all) {
>       refined = false;
>     }
>     if (!refined) x = plain;
>     cell.point = static_cast<std::uint32_t>(out.points.size());
>     out.points.push_back(x);
>     out.meets.push_back(static_cast<std::uint8_t>(std::min<std::size_t>(seen.size(), 255)));
>     out.refined.push_back(refined ? 1 : 0);
>     Pending later;
>     later.point = cell.point;
>     later.plain = plain;
>     later.mean = mean;
>     later.count = static_cast<std::uint8_t>(seen.size());
>     for (std::size_t s = 0; s < seen.size(); ++s) {
>       later.patch[s] = seen[s].patch;
>       later.crossing_normal[s] = crossing_normal[s];
>       later.own_normal[s] = own_normal[s];
>     }
>     pending.push_back(later);
>   }
>
>   // ---- a refined corner must lie on the surface of the whole shape. One that does not (an
>   // offset above the piece moved the surface away from the piece's own faces) goes back to the
>   // planes of its crossings.
>   {
>     std::vector<Vec3> to_check;
>     std::vector<std::size_t> which;
>     for (std::size_t q = 0; q < pending.size(); ++q) {
>       if (out.refined[pending[q].point] != 0) {
>         to_check.push_back(out.points[pending[q].point]);
>         which.push_back(q);
>       }
>     }
>     std::vector<eval::Sample> checked;
>     ask(evaluator, to_check, false, options.within_mm, checked, out.asked);
>     const double on = 1e-7 * (1.0 + norm(bounds.lo) + norm(bounds.hi));
>     for (std::size_t c = 0; c < to_check.size(); ++c) {
>       if (std::abs(checked[c].value) <= on + checked[c].error_bound) continue;
>       const Pending& p = pending[which[c]];
>       out.points[p.point] = p.plain;
>       out.refined[p.point] = 0;
>     }
>   }
>   // ---- a corner that is not on its faces' own surfaces is put on the surface of the whole
>   // shape along the field's gradient, as long as that keeps it near its cell's crossings. The
>   // planes of the crossings alone leave it outside a round face by the sagitta of its cell.
>   {
>     std::vector<Vec3> at;
>     std::vector<std::size_t> which;
>     for (std::size_t q = 0; q < pending.size(); ++q) {
>       if (out.refined[pending[q].point] == 0) {
>         at.push_back(out.points[pending[q].point]);
>         which.push_back(q);
>       }
>     }
>     std::vector<eval::Sample> there;
>     for (int round = 0; round < 3 && !at.empty(); ++round) {
>       ask(evaluator, at, true, options.within_mm, there, out.asked);
>       for (std::size_t c = 0; c < at.size(); ++c) {
>         const eval::Sample& f = there[c];
>         if (f.status == eval::Status::Unknown || !std::isfinite(f.value)) continue;
>         if (!(norm(f.gradient) > 0.5)) continue;
>         const Vec3 next = at[c] - f.value * f.gradient;
>         if (!is_finite(next) || norm(next - pending[which[c]].mean) > 1.5 * h) continue;
>         at[c] = next;
>       }
>     }
>     for (std::size_t c = 0; c < at.size(); ++c) out.points[pending[which[c]].point] = at[c];
>   }
>   for (const Pending& p : pending) {
>     const bool refined = out.refined[p.point] != 0;
>     out.not_refined += refined ? 0 : 1;
>     if (p.count == 1) {
>       ++out.on_faces;
>       continue;
>     }
>     if (p.count > 2) {
>       ++out.on_corners;
>       continue;
>     }
>     ++out.on_edges;
>     // The two normals at the corner: of the faces' own surfaces when it lies on them. Otherwise
>     // of the two pieces' own distance there, so that two faces of one piece that an offset has
>     // rounded into each other show as smooth, which they are.
>     Vec3 normal[2];
>     for (int s = 0; s < 2; ++s) {
>       normal[s] = refined ? p.own_normal[s] : p.crossing_normal[s];
>       if (refined) continue;
>       const query::FaceGeometry& face = face_of(p.patch[s]);
>       if (!face.piece) continue;
>       const Vec3 g = compile::leaf_eval(program, face.leaf, out.points[p.point]).gradient;
>       if (norm(g) > 0.5) normal[s] = dot(g, p.crossing_normal[s]) < 0.0 ? -1.0 * g : g;
>     }
>     const int a = p.patch[0].bits < p.patch[1].bits ? 0 : 1;
>     out.edges.push_back({p.point, p.patch[a], p.patch[1 - a], normal[a], normal[1 - a]});
>   }
>
>   // ---- two triangles a line, each with the record of the face the line crosses
>   job.report("triangles", 0.9);
>   out.triangles.reserve(lines.size() * 6);
>   out.records.reserve(lines.size() * 2);
>   for (std::uint32_t l = 0; l < lines.size(); ++l) {
>     std::array<std::uint32_t, 4> q;
>     for (int c = 0; c < 4; ++c) q[c] = work[round_line[l][c]].point;
>     // Counter-clockwise seen from the higher end: right when that end is outside.
>     if (inside[lines[l].to] != 0) std::swap(q[1], q[3]);
>     const std::uint32_t tri[2][3] = {{q[0], q[1], q[2]}, {q[0], q[2], q[3]}};
>     for (const auto& t : tri) {
>       out.triangles.insert(out.triangles.end(), {t[0], t[1], t[2]});
>       out.records.push_back(crossings[l].patch);
>     }
>   }
>   job.report("done", 1.0);
>   return out;
> }
>
> std::uint64_t open_sides(const ExportMesh& mesh) {
>   std::unordered_map<std::uint64_t, std::int32_t> uses;
>   uses.reserve(mesh.triangles.size());
>   for (std::size_t t = 0; t + 2 < mesh.triangles.size(); t += 3) {
>     for (int s = 0; s < 3; ++s) {
>       const std::uint64_t a = mesh.triangles[t + s];
>       const std::uint64_t b = mesh.triangles[t + (s + 1) % 3];
>       // A side run one way counts +1 and the other way -1: a closed mesh ends at 0 everywhere.
>       if (a < b) {
>         ++uses[(a << 32) | b];
>       } else {
>         --uses[(b << 32) | a];
>       }
>     }
>   }
>   std::uint64_t open = 0;
>   for (const auto& [side, count] : uses) open += count != 0 ? 1 : 0;
>   return open;
> }
>
> std::string stl_bytes(const ExportMesh& mesh) {
>   const std::uint32_t count = static_cast<std::uint32_t>(mesh.triangles.size() / 3);
>   std::string out(80, '\0');
>   const char title[] = "fieldgeom export mesh, millimetres";
>   std::memcpy(out.data(), title, sizeof title - 1);
>   const auto put = [&](const void* bytes, std::size_t n) {
>     out.append(static_cast<const char*>(bytes), n);
>   };
>   put(&count, 4);
>   for (std::uint32_t t = 0; t < count; ++t) {
>     const Vec3& a = mesh.points[mesh.triangles[3 * t]];
>     const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
>     const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
>     Vec3 n = cross(b - a, c - a);
>     const double l = norm(n);
>     n = l > 0.0 ? n / l : Vec3{};
>     const float numbers[12] = {
>         static_cast<float>(n.x), static_cast<float>(n.y), static_cast<float>(n.z),
>         static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z),
>         static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z),
>         static_cast<float>(c.x), static_cast<float>(c.y), static_cast<float>(c.z)};
>     put(numbers, sizeof numbers);
>     const std::uint16_t nothing = 0;
>     put(&nothing, 2);
>   }
>   return out;
> }
>
> std::string records_text(const ExportMesh& mesh) {
>   static const char kDigits[] = "0123456789abcdef";
>   std::string out;
>   out.reserve(mesh.records.size() * 17);
>   for (const PatchId& p : mesh.records) {
>     for (int shift = 60; shift >= 0; shift -= 4) out.push_back(kDigits[(p.bits >> shift) & 15]);
>     out.push_back('\n');
>   }
>   return out;
> }
>
> Creases creases(const compile::Program& program, const eval::Evaluator& evaluator,
>                 const ExportMesh& mesh) {
>   (void)program;
>   Creases out;
>   out.points.reserve(mesh.edges.size());
>   std::vector<Vec3> beside;
>   std::vector<std::size_t> asked_for;
>   const double step = 1e-3 * (mesh.cell > 0.0 ? mesh.cell : 1.0);
>   for (const EdgePoint& e : mesh.edges) {
>     CreasePoint c;
>     c.point = mesh.points[e.point];
>     c.a = e.a;
>     c.b = e.b;
>     const Vec3 turn = cross(e.normal_a, e.normal_b);
>     const double sine = norm(turn);
>     c.angle = std::atan2(sine, dot(e.normal_a, e.normal_b)) * 180.0 / std::numbers::pi;
>     if (c.angle > kSmoothDegrees && sine > 0.0) {
>       c.along = turn / sine;
>       const Vec3 across = e.normal_a - e.normal_b;
>       beside.push_back(c.point + (step / norm(across)) * across);
>       asked_for.push_back(out.points.size());
>       c.kind = CreaseKind::Convex;  // until the field says otherwise, below
>     }
>     out.points.push_back(c);
>   }
>   std::vector<eval::Sample> samples;
>   ask(evaluator, beside, false, 0.0, samples, out.asked);
>   for (std::size_t q = 0; q < beside.size(); ++q) {
>     out.points[asked_for[q]].kind =
>         samples[q].value < 0.0 ? CreaseKind::Concave : CreaseKind::Convex;
>   }
>   // By pair of faces.
>   std::map<std::pair<std::uint64_t, std::uint64_t>, Crease> by_pair;
>   for (const CreasePoint& c : out.points) {
>     const auto [it, added] = by_pair.try_emplace({c.a.bits, c.b.bits});
>     Crease& e = it->second;
>     if (added) {
>       e.a = c.a;
>       e.b = c.b;
>       e.kind = c.kind;
>       e.least_angle = c.angle;
>       e.most_angle = c.angle;
>       e.at = c.point;
>     }
>     if (e.kind != c.kind) e.kind = CreaseKind::Mixed;
>     e.least_angle = std::min(e.least_angle, c.angle);
>     e.most_angle = std::max(e.most_angle, c.angle);
>     ++e.points;
>   }
>   out.edges.reserve(by_pair.size());
>   for (const auto& [pair, e] : by_pair) out.edges.push_back(e);
>   return out;
> }
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Array_14]] - `imports` [EXTRACTED]
- [[CellWork]] - `contains` [EXTRACTED]
- [[Crossing_2]] - `contains` [EXTRACTED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[Plane_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[ask()_2]] - `contains` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[creases()]] - `contains` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[export_mesh()]] - `contains` [EXTRACTED]
- [[key()]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[onto()]] - `contains` [EXTRACTED]
- [[open_sides()]] - `contains` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[records_text()]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[stl_bytes()]] - `contains` [EXTRACTED]
- [[unordered_map_8]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185