---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# brick_tree.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_tree.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h) · 1,137 lines

Recent commits:

- 2026-12-10 · `bf23d964c` · GPU: building the bricks takes half the memory it took
- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Building the octree of a solid level by level, as a row of steps that each do the same small
// thing many times over, independently. `Exec` says where the steps run: on the processor's
// threads (src/brep/bricks_build.cpp) or on the graphics card (src/gpu/brick_engine.cu). Both give
// the same bits. The header comment of bricks_build.cpp says what a cell keeps and why.
//
// Long lists are cut into chunks, so that the first levels, with few cells and long lists, keep as
// many threads busy as the later ones.
```

> [!abstract]- Full source (1,137 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Building the octree of a solid level by level, as a row of steps that each do the same small
> // thing many times over, independently. `Exec` says where the steps run: on the processor's
> // threads (src/brep/bricks_build.cpp) or on the graphics card (src/gpu/brick_engine.cu). Both give
> // the same bits. The header comment of bricks_build.cpp says what a cell keeps and why.
> //
> // Long lists are cut into chunks, so that the first levels, with few cells and long lists, keep as
> // many threads busy as the later ones.
> #pragma once
>
> #include <algorithm>
> #include <cstddef>
> #include <cstdint>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/brep/brick_fine.h"
> #include "fieldgeom/brep/brick_parts.h"
>
> #ifdef __CUDACC__
> #define FG_STEP __device__
> #else
> #define FG_STEP
> #endif
>
> namespace fg::brep::brick {
>
> using u32 = std::uint32_t;
>
> struct Plan {
>   P<double> mid;  // the centre of the cube, in the world
>   double half;    // half its side
>   double most_error;
>   double far_error;
>   double worth;
>   double tolerance;
>   double slack;
>   double eps;  // the rounding of float64 on a solid of this size
>   u32 entries;
>   u32 most_cells;
>   int deepest;
>   float same;  // points this close together are one for float32
> };
>
> struct Place {
>   u32 x, y, z, level;
> };
> FG_HD P<double> centre_of(const Plan& plan, const Place& at) {
>   const double step = 1.0 / static_cast<double>(1U << at.level);
>   return {plan.half * ((2.0 * at.x + 1.0) * step - 1.0),
>           plan.half * ((2.0 * at.y + 1.0) * step - 1.0),
>           plan.half * ((2.0 * at.z + 1.0) * step - 1.0)};
> }
> FG_HD double half_of(const Plan& plan, u32 level) {
>   return plan.half / static_cast<double>(1U << level);
> }
> // From the centre of a cell to its corners.
> FG_HD double corner_of(const Plan& plan, u32 level) {
>   return half_of(plan, level) * 1.7320508075688772 * (1.0 + 1e-6) + plan.eps;
> }
> FG_HD P<float> low(const P<double>& v) {
>   return {static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z)};
> }
>
> constexpr u32 kChunk = 64;
> constexpr u32 kInBit = 0x80000000U;  // of a face in a cell's list: every foot is inside it
> constexpr float kOff = 1e30F;
>
> // How many chunks a list of n takes.
> FG_HD u32 chunks(u32 n) { return (n + kChunk - 1) / kChunk; }
>
> // The cells of one level that are to be split, with their lists.
> template <class Exec>
> struct Level {
>   template <class T>
>   using Array = typename Exec::template Array<T>;
>   explicit Level(Exec& run)
>       : place(run),
>         upper(run),
>         block(run),
>         face0(run),
>         use0(run),
>         face(run),
>         vote0(run),
>         vote(run),
>         use(run) {}
>
>   Array<Place> place;
>   Array<float> upper;      // the solid is at most this far from the centre
>   Array<u32> block;        // where the entries of its eight children are, in eights
>   Array<u32> face0, use0;  // where its lists start, with one more at the end
>   Array<u32> face;         // index, with kInBit
>   Array<u32> vote0;        // by face of the list: where its votes start, with one more at the end
>   Array<u32> vote;
>   Array<u32> use;
>   u32 cells = 0;
> };
>
> template <class Exec>
> struct Tree {
>   template <class T>
>   using Array = typename Exec::template Array<T>;
>   explicit Tree(Exec& run)
>       : grid(run), nodes(run), cells(run), words(run), places(run), open(run) {}
>
>   Array<u32> grid;
>   Array<u32> nodes;
>   Array<Cell> cells;
>   Array<float> words;
>   Array<Place> places;  // of the cells
>   Array<u32> open;      // of the cells: the surface may pass through
>   u32 blocks = 0;
>   u32 cell_count = 0;
>   u32 word_count = 0;
>   int grid_level = 0;
> };
>
> // What a child knows about the solid around its centre.
> struct CellSum {
>   Anchors<float> near;
>   float upper;
> };
> // What a chunk of a face's boundary says about a foot point.
> struct VoteSum {
>   Anchors<float> near;
>   float lowest, nearest, in, out, tau;
> };
> constexpr u32 kGone = 9;
> // A face and one child.
> struct FaceSum {
>   P<float> q;    // the foot of the centre
>   float lower;   // the face is at least this far
>   float upper;   // its surface is at most this far
>   float own;     // what float32 may move q along the surface
>   float wide;    // all feet of the cell are this near to q
>   float limit;   // no piece of the boundary farther from q than this counts
>   float lowest;  // the boundary is at least this far from q
>   u32 ok;        // q is the one foot of the centre
>   u32 told;      // a Vote, or kGone
> };
> // What becomes of a child.
> struct Fate {
>   u32 split, words, count, side;
>   float error;
> };
>
> // Where everything of one batch is. Filled step by step.
> template <bool kPatches>
> struct Batch {
>   Plan plan;
>   PartsT<float> parts;
>   PartsT<double> exact;
>   Patches patches;
>   // The parents.
>   const Place* parent;
>   const float* parent_upper;
>   const u32* parent_block;
>   const u32* face0;
>   const u32* use0;
>   const u32* face;
>   const u32* vote0;
>   const u32* vote;
>   const u32* use;
>   u32 p0;
>   // The children.
>   Place* place;
>   CellSum* cell;
>   Fate* fate;
>   // Children and their parent's uses, in chunks.
>   u32* item0;
>   u32* item_of;
>   CellSum* item;
>   u32* stay;  // how many of the chunk stay, and then where they go
>   // Children and their parent's faces.
>   u32* seg0;
>   u32* seg_of;
>   FaceSum* seg;
>   Anchors<float>* rim;  // the points of the face's boundary nearest to q
>   u32* keep;
>   // And the boundaries of those faces, in chunks.
>   u32* part0;
>   u32* part_of;
>   VoteSum* part;
>   u32* left;
>   // The new lists.
>   u32* new_face;
>   u32* new_vote0;
>   u32* new_vote;
>   u32* new_use;
>   float* new_lower;
>   float* new_limit;
>
>   FG_HD u32 parent_of(u32 child) const { return p0 + child / 8; }
>   FG_HD P<float> centre(u32 child) const { return low(centre_of(plan, place[child])); }
>   FG_HD float H(u32 child) const { return static_cast<float>(corner_of(plan, place[child].level)); }
>   FG_HD u32 ref_of(u32 s) const { return face0[parent_of(seg_of[s])] + (s - seg0[seg_of[s]]); }
>   FG_HD const FaceT<float>& face_of(u32 ref) const { return parts.faces[face[ref] & ~kInBit]; }
>   // What float32 may be off when a feature is compared with others.
>   FG_HD float pad(float err) const {
>     return 8.0F * err + static_cast<float>(10.0 * (plan.eps + kSame) + kStray);
>   }
>   FG_HD void corners(u32 child, Corners<float>& o) const {
>     o.start(centre(child), static_cast<float>(half_of(plan, place[child].level) * (1.0 + 1e-6)));
>   }
>
>   template <class Limit, class See>
>   FG_HD bool pieces_of(const UseT<float>& u, u32 child, int tries, const Limit& limit,
>                        const See& see) const {
>     const P<double> c = centre_of(plan, place[child]);
>     return each_piece(patches, u.by, plan.mid.x + c.x, plan.mid.y + c.y, plan.mid.z + c.z,
>                       {0.0F, 0.0F, 0.0F}, 0.0F, tries, limit, see);
>   }
>   // A place of a part of a freeform face, nearer than `reach` to the centre of a child and about
>   // the nearest. A little nearer is not worth a longer search. Without one, far is `reach`.
>   struct OnPatch {
>     float far;
>     P<float> x;
>   };
>   FG_HD OnPatch on_patch(const UseT<float>& u, u32 child, float reach) const {
>     const P<float> at = centre(child);
>     const float little = 0.25F * H(child);
>     OnPatch o{reach, at};
>     float limit = reach;
>     pieces_of(
>         u, child, kTriesToFind, [&limit] { return limit; },
>         [&](const PatchFootF& f) {
>           if (f.told == kHere && f.far < o.far) {
>             o.far = f.far;
>             o.x = {at.x - f.y.x, at.y - f.y.y, at.z - f.y.z};
>             limit = f.far - little;
>           }
>         });
>     return o;
>   }
>   // May the part be nearer than `reach` to the centre of a child?
>   FG_HD bool patch_near(const UseT<float>& u, u32 child, float reach) const {
>     float limit = reach;
>     const bool all = pieces_of(
>         u, child, kTriesToTell, [&limit] { return limit; },
>         [&limit](const PatchFootF&) { limit = -kOff; });  // one is enough
>     return !all || limit < reach;
>   }
>   FG_HD bool use_stays(u32 child, const P<float>& c, float h, const Corners<float>& at,
>                        u32 id) const {
>     const UseT<float>& u = parts.uses[id];
>     const CurveT<float>& k = parts.curves[u.curve];
>     const float T = cell[child].upper + 2.0F * h;
>     const NearT<float> n = near_to(k, u.n, c);
>     if (k.kind == kDark) {
>       return n.dist - k.err <= T + static_cast<float>(plan.slack) + 0.01F;
>     }
>     if (n.dist - k.err - k.off > T + pad(k.err) || span(k, c, h) == kNone ||
>         (k.kind == kPoint && beaten(parts, u, c, h)) || at.beats(c, k, n.x, pad(k.err))) {
>       return false;
>     }
>     // A slanted face fills little of its box.
>     const float reach = T + pad(k.err) + k.err + k.off;
>     return !is_patch<kPatches>(k.kind) || patch_near(u, child, reach);
>   }
>   FG_HD void feet(u32 s, const FaceT<float>& f, Corners<float>& o) const {
>     Corners<float> at;
>     corners(seg_of[s], at);
>     feet_of(f, at, seg[s].q, H(seg_of[s]), seg[s].wide, o);
>     o.measure(rim[s]);
>   }
>   FG_HD bool vote_stays(u32 s, const Corners<float>& at, u32 id) const {
>     const FaceSum& f = seg[s];
>     const UseT<float>& u = parts.uses[id];
>     const CurveT<float>& k = parts.curves[u.curve];
>     const NearT<float> n = near_to(k, u.n, f.q);
>     return !(n.dist - k.err - k.off > f.limit) && span(k, f.q, f.wide) != kNone &&
>            !(k.kind == kPoint && beaten(parts, u, f.q, f.wide)) &&
>            !at.beats(f.q, k, n.x, pad(k.err) + f.own);
>   }
>
>   FG_HD u32 faces_from(u32 child) const { return keep[seg0[child]]; }
>   FG_HD u32 uses_from(u32 child) const { return stay[item0[child]]; }
>   FG_HD u32 votes_from(u32 child) const { return left[part0[seg0[child]]]; }
>
>   // Writes the list of a child, or only counts (to == nullptr). False: it is too long.
>   FG_HD bool write(u32 child, float* to, Writer& w) const {
>     w.parts = exact;
>     w.c = centre_of(plan, place[child]);
>     w.H = corner_of(plan, place[child].level);
>     w.D = cell[child].upper + 2.0 * w.H + plan.eps;
>     w.eps = plan.eps;
>     w.out.to = to;
>     w.begin();
>     const u32 f0 = faces_from(child);
>     const u32 f1 = faces_from(child + 1);
>     // The nearest few faces first: the kernel then skips most of the others.
>     constexpr u32 kFirst = 8;
>     u32 first[kFirst];
>     u32 firsts = 0;
>     const auto taken = [&](u32 k) {
>       for (u32 j = 0; j < firsts; ++j) {
>         if (first[j] == k) {
>           return true;
>         }
>       }
>       return false;
>     };
>     const auto one = [&](u32 k) {
>       const bool in = (new_face[k] & kInBit) != 0U;
>       return w.face(new_face[k] & ~kInBit, new_vote + new_vote0[k],
>                     in ? 0U : new_vote0[k + 1] - new_vote0[k], new_limit[k]);
>     };
>     while (firsts < kFirst && firsts < f1 - f0) {
>       u32 best = f1;
>       for (u32 k = f0; k < f1; ++k) {
>         if ((best == f1 || new_lower[k] < new_lower[best]) && !taken(k)) {
>           best = k;
>         }
>       }
>       first[firsts++] = best;
>       if (!one(best)) {
>         return false;
>       }
>     }
>     for (u32 k = f0; k < f1; ++k) {
>       if (!taken(k) && !one(k)) {
>         return false;
>       }
>     }
>     for (u32 k = uses_from(child); k < uses_from(child + 1); ++k) {
>       w.entry(new_use[k]);
>     }
>     w.error *= 1.0 + 1e-3;
>     return true;
>   }
>
>   FG_HD Fate decide(u32 child, bool full) const {
>     const u32 level = place[child].level;
>     const double h = corner_of(plan, level);
>     // Far from the solid the error comes from the distance itself, and splitting does not help.
>     const double far = cell[child].upper - 2.0 * h;
>     const double most_error = most(plan.most_error, plan.far_error * far);
>     const bool too_far = distance_error(0.0, far, 0.0) > most_error;
>     const bool may = static_cast<int>(level) < plan.deepest && !full && !too_far;
>     // Splitting makes eight cells out of one, and is worth that only where enough points fall
>     // into the cell and have enough work there. The shares of one level add up to its mean work,
>     // so no level splits more than (mean work) / worth cells.
>     double share = 1.0;
>     for (u32 k = 0; k < level; ++k) {
>       share *= 0.125;
>     }
>     const auto split = [&](double work) {
>       return may && work > plan.entries && work * share > plan.worth;
>     };
>     const u32 size =
>         faces_from(child + 1) - faces_from(child) + uses_from(child + 1) - uses_from(child);
>     Fate o{1, 0, 0, kOpen, 0.0F};
>     if (size > 96U && split(size)) {
>       return o;
>     }
>     Writer w{};
>     const bool written = size < 4000U && write(child, nullptr, w);
>     const bool good = written && w.error <= most_error;
>     // What a point of the reference costs, when one entry costs 1. Measured on 12 threads: about
>     // 5 us against 5 ns.
>     if (split(good ? static_cast<double>(w.cost) : 1000.0)) {
>       return o;
>     }
>     o.split = 0;
>     o.words = good ? w.out.size : 0U;
>     o.count = good ? w.count : level;
>     o.side = good ? kOpen : kAllRedo;
>     o.error = good ? static_cast<float>(w.error) * 1.000001F : (written ? 2.0F : 1.0F);
>     return o;
>   }
>
>   // May the surface pass through the child?
>   FG_HD bool is_open(u32 child) const {
>     const P<float> c = centre(child);
>     const float clear = H(child) + static_cast<float>(plan.slack) + pad(0.0F);
>     for (u32 k = faces_from(child); k < faces_from(child + 1); ++k) {
>       if (!(new_lower[k] > clear)) {
>         return true;
>       }
>     }
>     for (u32 k = uses_from(child); k < uses_from(child + 1); ++k) {
>       const UseT<float>& u = parts.uses[new_use[k]];
>       const CurveT<float>& curve = parts.curves[u.curve];
>       if (curve.kind == kDark || !(near_to(curve, u.n, c).dist - curve.err - curve.off > clear)) {
>         return true;
>       }
>     }
>     return false;
>   }
> };
>
> // Turns n counts into places, with the total in the last of n + 1, and returns the total.
> template <class Exec>
> u32 scan(Exec& run, u32* v, u32 n) {
>   constexpr u32 kBlock = 256;
>   const u32 blocks = n / kBlock + 1;
>   typename Exec::template Array<u32> sums(run);
>   u32* s = nullptr;
>   if (blocks > 1) {
>     sums.resize(blocks + 1);
>     s = sums.data();
>     run(blocks, [=] FG_STEP(u32 b) {
>       u32 sum = 0;
>       for (u32 i = b * kBlock; i < (b + 1) * kBlock && i < n; ++i) {
>         sum += v[i];
>       }
>       s[b] = sum;
>     });
>     scan(run, s, blocks);
>   }
>   run(blocks, [=] FG_STEP(u32 b) {
>     u32 sum = s != nullptr ? s[b] : 0U;
>     for (u32 i = b * kBlock; i < (b + 1) * kBlock && i <= n; ++i) {
>       const u32 x = i < n ? v[i] : 0U;
>       v[i] = sum;
>       sum += x;
>     }
>   });
>   return run.read(v + n);
> }
>
> // For every part, which of the n lists it belongs to. `first` is what scan() made.
> template <class Exec>
> void owners(Exec& run, const u32* first, u32 n, u32* out) {
>   run(n, [=] FG_STEP(u32 i) {
>     for (u32 k = first[i]; k < first[i + 1]; ++k) {
>       out[k] = i;
>     }
>   });
> }
>
> // Builds the children of the parents [p0, p1). Cells that are done go into the tree, the others
> // into `next`.
> template <bool kPatches, class Exec>
> void grow(Exec& run, const Plan& plan, const PartsT<float>& parts, const PartsT<double>& exact,
>           const Patches& patches, const Level<Exec>& from, u32 p0, u32 p1, Level<Exec>& next,
>           Tree<Exec>& tree) {
>   using Counts = typename Exec::template Array<u32>;
>   const u32 children = 8 * (p1 - p0);
>   Batch<kPatches> b{};
>   b.plan = plan;
>   b.parts = parts;
>   b.exact = exact;
>   b.patches = patches;
>   b.parent = from.place.data();
>   b.parent_upper = from.upper.data();
>   b.parent_block = from.block.data();
>   b.face0 = from.face0.data();
>   b.use0 = from.use0.data();
>   b.face = from.face.data();
>   b.vote0 = from.vote0.data();
>   b.vote = from.vote.data();
>   b.use = from.use.data();
>   b.p0 = p0;
>
>   typename Exec::template Array<Place> place(run);
>   typename Exec::template Array<CellSum> cell(run);
>   typename Exec::template Array<Fate> fate(run);
>   Counts item0(run), seg0(run);
>   b.place = place.resize(children);
>   b.cell = cell.resize(children);
>   b.fate = fate.resize(children);
>   b.item0 = item0.resize(children + 1);
>   b.seg0 = seg0.resize(children + 1);
>   run(children, [=] FG_STEP(u32 i) {
>     const u32 p = b.parent_of(i);
>     const Place& at = b.parent[p];
>     b.place[i] = {2 * at.x + (i & 1U), 2 * at.y + ((i >> 1) & 1U), 2 * at.z + ((i >> 2) & 1U),
>                   at.level + 1};
>     b.item0[i] = chunks(b.use0[p + 1] - b.use0[p]);
>     b.seg0[i] = b.face0[p + 1] - b.face0[p];
>   });
>   const u32 items = scan(run, b.item0, children);
>   const u32 segs = scan(run, b.seg0, children);
>   Counts item_of(run), seg_of(run), stay(run), keep(run), part0(run);
>   typename Exec::template Array<CellSum> item(run);
>   typename Exec::template Array<FaceSum> seg(run);
>   typename Exec::template Array<Anchors<float>> rim(run);
>   b.item_of = item_of.resize(items);
>   b.item = item.resize(items);
>   b.stay = stay.resize(items + 1);
>   b.seg_of = seg_of.resize(segs);
>   b.seg = seg.resize(segs);
>   b.rim = rim.resize(segs);
>   b.keep = keep.resize(segs + 1);
>   b.part0 = part0.resize(segs + 1);
>   if (!run.ok()) {
>     return;
>   }
>   owners(run, b.item0, children, b.item_of);
>   owners(run, b.seg0, children, b.seg_of);
>
>   // How near the edges and corners are to the centre of the child.
>   run(items, [=] FG_STEP(u32 i) {
>     const u32 child = b.item_of[i];
>     const u32 p = b.parent_of(child);
>     const P<float> c = b.centre(child);
>     CellSum s;
>     s.near.count = 0;
>     s.upper = kOff;
>     const u32 at = b.use0[p] + (i - b.item0[child]) * kChunk;
>     for (u32 k = at; k < at + kChunk && k < b.use0[p + 1]; ++k) {
>       const UseT<float>& u = b.parts.uses[b.use[k]];
>       const CurveT<float>& curve = b.parts.curves[u.curve];
>       if (curve.kind == kDark || curve.kind == kRedo) {
>         continue;
>       }
>       const NearT<float> n = near_to(curve, u.n, c);
>       const float err = curve.err + curve.off;
>       if (is_patch<kPatches>(curve.kind)) {
>         const float reach = smaller(s.upper, b.parent_upper[p] + 2.0F * b.H(child)) + b.pad(err);
>         if (n.dist > reach) {
>           continue;
>         }
>         const auto f = b.on_patch(u, child, reach);
>         if (f.far < reach) {
>           s.upper = smaller(s.upper, f.far + err);
>           s.near.offer(f.far + err, f.x, err, b.plan.same);
>         }
>         continue;
>       }
>       s.upper = smaller(s.upper, n.dist + err);
>       s.near.offer(n.dist + err, n.x, err, b.plan.same);
>     }
>     b.item[i] = s;
>   });
>   run(children, [=] FG_STEP(u32 i) {
>     const u32 p = b.parent_of(i);
>     const P<double> moved = centre_of(b.plan, b.place[i]) - centre_of(b.plan, b.parent[p]);
>     CellSum s;
>     s.near.count = 0;
>     s.upper = b.parent_upper[p] < kOff
>                   ? 1.000001F * (b.parent_upper[p] + static_cast<float>(norm(moved)))
>                   : kOff;
>     for (u32 k = b.item0[i]; k < b.item0[i + 1]; ++k) {
>       s.upper = smaller(s.upper, b.item[k].upper);
>       s.near.offer(b.item[k].near, b.plan.same);
>     }
>     b.cell[i] = s;
>   });
>
>   // Where the foot of the centre is on each face.
>   run(segs, [=] FG_STEP(u32 i) {
>     const u32 child = b.seg_of[i];
>     const u32 ref = b.ref_of(i);
>     const FaceT<float>& f = b.parts.faces[b.face[ref] & ~kInBit];
>     const P<float> c = b.centre(child);
>     const FootT<float> q = foot(f, c);
>     const P<float> box{held(c.x, f.lo.x, f.hi.x), held(c.y, f.lo.y, f.hi.y),
>                        held(c.z, f.lo.z, f.hi.z)};
>     bool round = false;
>     FaceSum s;
>     s.q = q.q;
>     s.lower = larger(q.dist, norm(c - box)) - f.err;
>     s.upper = q.dist + f.err;
>     s.wide = spread(f, c, b.H(child), round) + static_cast<float>(b.plan.eps);
>     // Where the feet go all the way round the axis, any point of the surface will do for q.
>     s.own = round ? 4.0F * f.err : 4.0F * f.err * (1.0F + q.stretch);
>     s.wide += s.own;
>     s.limit = kOff;
>     s.lowest = 0.0F;
>     s.ok = q.ok && q.stretch < 1e6F ? 1U : 0U;
>     s.told = (b.face[ref] & kInBit) != 0U ? static_cast<u32>(kIn) : static_cast<u32>(kUnsure);
>     if (s.lower > b.cell[child].upper + 2.0F * b.H(child) + b.pad(f.err)) {
>       s.told = kGone;
>     }
>     b.part0[i] = s.told == kUnsure ? chunks(b.vote0[ref + 1] - b.vote0[ref]) : 0U;
>     b.seg[i] = s;
>   });
>   const u32 part_count = scan(run, b.part0, segs);
>   Counts part_of(run), left(run);
>   typename Exec::template Array<VoteSum> part(run);
>   b.part_of = part_of.resize(part_count);
>   b.part = part.resize(part_count);
>   b.left = left.resize(part_count + 1);
>   if (!run.ok()) {
>     return;
>   }
>   owners(run, b.part0, segs, b.part_of);
>
>   // What the boundary of the face says about that foot.
>   run(part_count, [=] FG_STEP(u32 i) {
>     const u32 s = b.part_of[i];
>     const u32 ref = b.ref_of(s);
>     const FaceT<float>& f = b.face_of(ref);
>     const P<float> q = b.seg[s].q;
>     const float own = 4.0F * f.err * (1.0F + foot(f, b.centre(b.seg_of[s])).stretch);
>     VoteSum o;
>     o.near.count = 0;
>     o.lowest = o.nearest = o.in = o.out = kOff;
>     o.tau = 0.0F;
>     const u32 at = b.vote0[ref] + (i - b.part0[s]) * kChunk;
>     for (u32 k = at; k < at + kChunk && k < b.vote0[ref + 1]; ++k) {
>       const UseT<float>& u = b.parts.uses[b.vote[k]];
>       const CurveT<float>& curve = b.parts.curves[u.curve];
>       const NearT<float> n = near_to(curve, u.n, q);
>       const float err = curve.err + curve.off;
>       o.lowest = smaller(o.lowest, n.dist - err);
>       if (curve.kind != kRedo) {
>         o.nearest = smaller(o.nearest, n.dist + err);
>         o.near.offer(n.dist + err, n.x, err, b.plan.same);
>       }
>       if (n.on) {
>         const float tau =
>             own + 4.0F * curve.err + 6.0F * curve.off + static_cast<float>(2.0 * kSame);
>         o.tau = larger(o.tau, tau);
>         if (!(n.w < -tau)) {
>           o.in = smaller(o.in, n.dist);
>         }
>         if (!(n.w > tau)) {
>           o.out = smaller(o.out, n.dist);
>         }
>       }
>     }
>     b.part[i] = o;
>   });
>   run(segs, [=] FG_STEP(u32 i) {
>     FaceSum& s = b.seg[i];
>     if (s.told != kUnsure) {
>       return;
>     }
>     VoteSum o;
>     o.near.count = 0;
>     o.lowest = o.nearest = o.in = o.out = kOff;
>     o.tau = 0.0F;
>     for (u32 k = b.part0[i]; k < b.part0[i + 1]; ++k) {
>       const VoteSum& v = b.part[k];
>       o.lowest = smaller(o.lowest, v.lowest);
>       o.nearest = smaller(o.nearest, v.nearest);
>       o.in = smaller(o.in, v.in);
>       o.out = smaller(o.out, v.out);
>       o.tau = larger(o.tau, v.tau);
>       o.near.offer(v.near, b.plan.same);
>     }
>     s.lowest = o.lowest - s.own;
>     s.limit = o.nearest + 2.0F * s.wide;
>     if (s.ok != 0U && o.in + 2.0F * o.tau < o.out) {
>       s.told = kIn;
>     } else if (s.ok != 0U && o.out + 2.0F * o.tau < o.in) {
>       s.told = kOut;
>     }
>     b.rim[i] = o.near;
>   });
>
>   // With the faces, what is nearest to the centre of the child.
>   run(children, [=] FG_STEP(u32 i) {
>     CellSum s = b.cell[i];
>     for (u32 k = b.seg0[i]; k < b.seg0[i + 1]; ++k) {
>       const FaceSum& f = b.seg[k];
>       if (f.told == kIn && f.ok != 0U) {
>         s.upper = smaller(s.upper, f.upper);
>         s.near.offer(f.upper, f.q, b.face_of(b.ref_of(k)).err, b.plan.same);
>       }
>     }
>     b.cell[i] = s;
>   });
>
>   // Which faces stay, which pieces of their boundaries, and which edges and corners.
>   run(segs, [=] FG_STEP(u32 i) {
>     b.keep[i] = 0;
>     FaceSum& s = b.seg[i];
>     if (s.told == kGone) {
>       return;
>     }
>     const u32 child = b.seg_of[i];
>     const u32 ref = b.ref_of(i);
>     const FaceT<float>& f = b.face_of(ref);
>     const P<float> c = b.centre(child);
>     const float pad = b.pad(f.err);
>     const u32 told = s.told;
>     s.told = kGone;
>     if (s.lower > b.cell[child].upper + 2.0F * b.H(child) + pad) {
>       return;
>     }
>     Corners<float> at;
>     b.corners(child, at);
>     at.measure(b.cell[child].near);
>     if (at.beats_box(c, f.lo, f.hi, pad) || at.beats(c, f, foot(f, c), pad)) {
>       return;
>     }
>     bool in = (b.face[ref] & kInBit) != 0U;
>     if (!in && told != kUnsure &&
>         s.lowest > s.wide + static_cast<float>(2.0 * b.plan.tolerance) + pad) {
>       if (told == kOut) {
>         return;  // no foot of the cell is inside the face
>       }
>       in = true;
>     }
>     s.told = in ? static_cast<u32>(kIn) : static_cast<u32>(kUnsure);
>     b.keep[i] = 1;
>   });
>   run(part_count, [=] FG_STEP(u32 i) {
>     b.left[i] = 0;
>     const u32 s = b.part_of[i];
>     if (b.seg[s].told != kUnsure) {
>       return;
>     }
>     const u32 ref = b.ref_of(s);
>     Corners<float> feet;
>     b.feet(s, b.face_of(ref), feet);
>     const u32 at = b.vote0[ref] + (i - b.part0[s]) * kChunk;
>     for (u32 k = at; k < at + kChunk && k < b.vote0[ref + 1]; ++k) {
>       b.left[i] += b.vote_stays(s, feet, b.vote[k]) ? 1U : 0U;
>     }
>   });
>   run(items, [=] FG_STEP(u32 i) {
>     const u32 child = b.item_of[i];
>     const u32 p = b.parent_of(child);
>     const P<float> c = b.centre(child);
>     const float h = b.H(child);
>     Corners<float> at;
>     b.corners(child, at);
>     at.measure(b.cell[child].near);
>     u32 count = 0;
>     const u32 first = b.use0[p] + (i - b.item0[child]) * kChunk;
>     for (u32 k = first; k < first + kChunk && k < b.use0[p + 1]; ++k) {
>       count += b.use_stays(child, c, h, at, b.use[k]) ? 1U : 0U;
>     }
>     b.stay[i] = count;
>   });
>
>   // The new lists.
>   const u32 kept_faces = scan(run, b.keep, segs);
>   const u32 kept_votes = scan(run, b.left, part_count);
>   const u32 kept_uses = scan(run, b.stay, items);
>   Counts new_face(run), new_vote0(run), new_vote(run), new_use(run);
>   typename Exec::template Array<float> new_lower(run), new_limit(run);
>   b.new_face = new_face.resize(kept_faces);
>   b.new_vote0 = new_vote0.resize(kept_faces + 1);
>   b.new_vote = new_vote.resize(kept_votes);
>   b.new_use = new_use.resize(kept_uses);
>   b.new_lower = new_lower.resize(kept_faces);
>   b.new_limit = new_limit.resize(kept_faces);
>   if (!run.ok()) {
>     return;
>   }
>   run(segs + 1, [=] FG_STEP(u32 i) {
>     if (i == segs) {
>       b.new_vote0[kept_faces] = kept_votes;
>       return;
>     }
>     if (b.keep[i] == b.keep[i + 1]) {
>       return;
>     }
>     const u32 to = b.keep[i];
>     b.new_face[to] = (b.face[b.ref_of(i)] & ~kInBit) | (b.seg[i].told == kIn ? kInBit : 0U);
>     b.new_vote0[to] = b.left[b.part0[i]];
>     b.new_lower[to] = b.seg[i].lower;
>     b.new_limit[to] = b.seg[i].limit;
>   });
>   run(part_count, [=] FG_STEP(u32 i) {
>     u32 to = b.left[i];
>     if (to == b.left[i + 1]) {
>       return;
>     }
>     const u32 s = b.part_of[i];
>     const u32 ref = b.ref_of(s);
>     Corners<float> feet;
>     b.feet(s, b.face_of(ref), feet);
>     const u32 at = b.vote0[ref] + (i - b.part0[s]) * kChunk;
>     for (u32 k = at; k < at + kChunk && k < b.vote0[ref + 1]; ++k) {
>       if (b.vote_stays(s, feet, b.vote[k])) {
>         b.new_vote[to++] = b.vote[k];
>       }
>     }
>   });
>   run(items, [=] FG_STEP(u32 i) {
>     u32 to = b.stay[i];
>     if (to == b.stay[i + 1]) {
>       return;
>     }
>     const u32 child = b.item_of[i];
>     const u32 p = b.parent_of(child);
>     const P<float> c = b.centre(child);
>     const float h = b.H(child);
>     Corners<float> at;
>     b.corners(child, at);
>     at.measure(b.cell[child].near);
>     const u32 first = b.use0[p] + (i - b.item0[child]) * kChunk;
>     for (u32 k = first; k < first + kChunk && k < b.use0[p + 1]; ++k) {
>       if (b.use_stays(child, c, h, at, b.use[k])) {
>         b.new_use[to++] = b.use[k];
>       }
>     }
>   });
>
>   // What becomes of each child.
>   const bool full = tree.cell_count > plan.most_cells;
>   Counts leaf_(run), word_(run), split_(run), sf_(run), sv_(run), su_(run);
>   u32* leaf = leaf_.resize(children + 1);
>   u32* word = word_.resize(children + 1);
>   u32* split = split_.resize(children + 1);
>   u32* sf = sf_.resize(children + 1);
>   u32* sv = sv_.resize(children + 1);
>   u32* su = su_.resize(children + 1);
>   run(children, [=] FG_STEP(u32 i) {
>     const Fate o = b.decide(i, full);
>     b.fate[i] = o;
>     leaf[i] = 1U - o.split;
>     word[i] = o.words;
>     split[i] = o.split;
>     sf[i] = o.split * (b.faces_from(i + 1) - b.faces_from(i));
>     sv[i] = o.split * (b.votes_from(i + 1) - b.votes_from(i));
>     su[i] = o.split * (b.uses_from(i + 1) - b.uses_from(i));
>   });
>   const u32 leaves = scan(run, leaf, children);
>   const u32 words = scan(run, word, children);
>   const u32 splits = scan(run, split, children);
>   const u32 more_faces = scan(run, sf, children);
>   const u32 more_votes = scan(run, sv, children);
>   const u32 more_uses = scan(run, su, children);
>
>   const u32 blocks = tree.blocks;
>   const u32 cells_before = tree.cell_count;
>   const u32 words_before = tree.word_count;
>   tree.blocks += splits;
>   tree.cell_count += leaves;
>   tree.word_count += words;
>   if (tree.word_count < words_before) {
>     run.fail("the solid needs more than 2^32 words of bricks");
>     return;
>   }
>   u32* nodes = tree.nodes.grow(std::size_t{8} * tree.blocks);
>   Cell* cells = tree.cells.grow(tree.cell_count);
>   Place* places = tree.places.grow(tree.cell_count);
>   u32* open = tree.open.grow(tree.cell_count);
>   float* out = tree.words.grow(tree.word_count);
>   if (!run.ok()) {
>     return;
>   }
>   run(children, [=] FG_STEP(u32 i) {
>     const u32 entry = 8 * b.parent_block[b.parent_of(i)] + i % 8;
>     const Fate& o = b.fate[i];
>     if (o.split != 0U) {
>       nodes[entry] = 8 * (blocks + split[i]);
>       return;
>     }
>     const u32 at = cells_before + leaf[i];
>     nodes[entry] = kLeafBit | at;
>     const P<double> c = centre_of(b.plan, b.place[i]);
>     Cell to;
>     to.x = b.plan.mid.x + c.x;
>     to.y = b.plan.mid.y + c.y;
>     to.z = b.plan.mid.z + c.z;
>     to.count = o.count;
>     to.side = o.side;
>     to.first = o.side == kAllRedo ? static_cast<u32>(o.error) : words_before + word[i];
>     to.error = o.side == kAllRedo ? 0.0F : o.error;
>     cells[at] = to;
>     places[at] = b.place[i];
>     open[at] = b.is_open(i) ? 1U : 0U;
>     if (o.side != kAllRedo) {
>       Writer w{};
>       b.write(i, out + to.first, w);
>     }
>   });
>
>   // The lists of the children that are split further.
>   const u32 n = next.cells;
>   const u32 nf = n == 0 ? 0U : run.read(next.face0.data() + n);
>   const u32 nu = n == 0 ? 0U : run.read(next.use0.data() + n);
>   const u32 nv = n == 0 ? 0U : run.read(next.vote0.data() + nf);
>   next.cells += splits;
>   Place* to_place = next.place.grow(next.cells);
>   float* to_upper = next.upper.grow(next.cells);
>   u32* to_block = next.block.grow(next.cells);
>   u32* to_face0 = next.face0.grow(next.cells + 1);
>   u32* to_use0 = next.use0.grow(next.cells + 1);
>   u32* to_face = next.face.grow(nf + more_faces);
>   u32* to_vote0 = next.vote0.grow(nf + more_faces + 1);
>   u32* to_vote = next.vote.grow(nv + more_votes);
>   u32* to_use = next.use.grow(nu + more_uses);
>   if (!run.ok()) {
>     return;
>   }
>   run(children + 1, [=] FG_STEP(u32 i) {
>     if (i == children) {
>       to_face0[n + splits] = nf + more_faces;
>       to_use0[n + splits] = nu + more_uses;
>       to_vote0[nf + more_faces] = nv + more_votes;
>       return;
>     }
>     if (b.fate[i].split == 0U) {
>       return;
>     }
>     const u32 at = n + split[i];
>     to_place[at] = b.place[i];
>     to_upper[at] = b.cell[i].upper;
>     to_block[at] = blocks + split[i];
>     to_face0[at] = nf + sf[i];
>     to_use0[at] = nu + su[i];
>     const u32 f0 = b.faces_from(i);
>     const u32 v0 = b.votes_from(i);
>     const u32 u0 = b.uses_from(i);
>     for (u32 k = f0; k < b.faces_from(i + 1); ++k) {
>       to_face[nf + sf[i] + (k - f0)] = b.new_face[k];
>       to_vote0[nf + sf[i] + (k - f0)] = nv + sv[i] + (b.new_vote0[k] - v0);
>     }
>     for (u32 k = v0; k < b.votes_from(i + 1); ++k) {
>       to_vote[nv + sv[i] + (k - v0)] = b.new_vote[k];
>     }
>     for (u32 k = u0; k < b.uses_from(i + 1); ++k) {
>       to_use[nu + su[i] + (k - u0)] = b.new_use[k];
>     }
>   });
> }
>
> // The level that is laid out flat.
> template <class Exec>
> void lay_out(Exec& run, int deepest, Tree<Exec>& tree) {
>   const int level = std::min(6, deepest);
>   tree.grid_level = level;
>   const u32 n = 1U << (3 * level);
>   u32* grid = tree.grid.resize(n);
>   const u32* nodes = tree.nodes.data();
>   if (!run.ok()) {
>     return;
>   }
>   run(n, [=] FG_STEP(u32 i) {
>     const u32 mask = (1U << level) - 1U;
>     const u32 x = i & mask;
>     const u32 y = (i >> level) & mask;
>     const u32 z = i >> (2 * level);
>     u32 at = 0;
>     for (int shift = level - 1; shift >= 0 && (at & kLeafBit) == 0U; --shift) {
>       at = nodes[at + (((z >> shift) & 1U) << 2 | ((y >> shift) & 1U) << 1 | ((x >> shift) & 1U))];
>     }
>     grid[i] = at;
>   });
> }
>
> // The side of every cell that the surface does not enter. First the cell is asked itself, at up to
> // 27 points. A cell that cannot tell takes the side of a neighbour: no surface lies between two
> // such cells that touch. Beside freeform faces asking is slow, so there a cell is asked at its
> // centre only, and at all the points if its neighbours cannot tell either.
> template <bool kPatches, class Exec>
> void sides(Exec& run, const Plan& plan, const View& view, Tree<Exec>& tree) {
>   const u32 n = tree.cell_count;
>   typename Exec::template Array<u32> one(run), two(run), changed_(run);
>   u32* now = one.resize(n);
>   u32* then = two.resize(n);
>   u32* changed = changed_.resize(n + 1);
>   const u32* open = tree.open.data();
>   Cell* cells = tree.cells.data();
>   const Place* places = tree.places.data();
>   if (!run.ok()) {
>     return;
>   }
>   for (const bool first : {true, false}) {
>     if (!first && !kPatches) {
>       break;
>     }
>     const int most = first && kPatches ? 1 : 27;
>     run(n, [=] FG_STEP(u32 i) {
>       if (first) {
>         now[i] = 0;
>       }
>       if (open[i] != 0U || cells[i].side == kAllRedo || now[i] != 0U) {
>         return;
>       }
>       const float half = 0.99F * static_cast<float>(half_of(plan, places[i].level));
>       u32 told = 0;
>       for (int k = 0; k < most && told == 0U; ++k) {
>         const V3 p{half * static_cast<float>((k + 1) % 3 - 1),
>                    half * static_cast<float>((k / 3 + 1) % 3 - 1),
>                    half * static_cast<float>((k / 9 + 1) % 3 - 1)};
>         const Answer a = evaluate<kPatches>(view, cells[i], p);
>         if (a.state == kCertified && size(a.value) > a.bound + view.slack) {
>           told = a.value > 0.0F ? 1U * kOutside : 1U * kInside;
>         }
>       }
>       now[i] = told;
>     });
>     for (int round = 0; round < 64; ++round) {
>       run(n, [=] FG_STEP(u32 i) {
>         then[i] = now[i];
>         changed[i] = 0;
>         if (open[i] != 0U || now[i] != 0U) {
>           return;
>         }
>         const Place& p = places[i];
>         const u32 wide = 1U << (static_cast<u32>(kLevels) - p.level);
>         u32 told = 0;
>         for (u32 k = 0; k < 24; ++k) {
>           u32 at[3] = {p.x * wide, p.y * wide, p.z * wide};
>           const u32 along = k / 8;
>           at[along] += (k & 4U) != 0U ? wide : 0xFFFFFFFFU;
>           at[(along + 1) % 3] += wide / 4 + ((k & 1U) != 0U ? wide / 2 : 0U);
>           at[(along + 2) % 3] += wide / 4 + ((k & 2U) != 0U ? wide / 2 : 0U);
>           if (at[along] < (1U << kLevels)) {
>             const u32 other = cell_of(view, at[0], at[1], at[2]);
>             told |= open[other] == 0U ? now[other] : 0U;
>           }
>         }
>         if (told == kOutside || told == kInside) {
>           then[i] = told;
>           changed[i] = 1;
>         }
>       });
>       std::swap(now, then);
>       if (scan(run, changed, n) == 0U) {
>         break;
>       }
>     }
>   }
>   run(n, [=] FG_STEP(u32 i) {
>     if (cells[i].side == kOpen && open[i] == 0U && (now[i] == kOutside || now[i] == kInside)) {
>       cells[i].side = now[i];
>     }
>   });
> }
>
> // `root`: one cell, the whole cube, with everything in its lists.
> template <class Exec>
> void build_tree(Exec& run, const Plan& plan, const PartsT<float>& parts,
>                 const PartsT<double>& exact, const Patches& patches, bool freeform,
>                 Level<Exec>& root, Tree<Exec>& tree) {
>   // How much may be in hand at once: candidate faces, and candidates of every other kind. The
>   // bits do not depend on it.
>   constexpr std::uint64_t kFaces = Exec::kFaces;
>   constexpr std::uint64_t kOthers = 16 * kFaces;
>   Level<Exec> other(run);
>   Level<Exec>* from = &root;
>   Level<Exec>* next = &other;
>   tree.blocks = 1;
>   while (from->cells != 0 && run.ok()) {
>     next->cells = 0;
>     const std::vector<u32> face0 = run.copy(from->face0.data(), from->cells + 1);
>     const std::vector<u32> use0 = run.copy(from->use0.data(), from->cells + 1);
>     const std::vector<u32> vote0 = run.copy(from->vote0.data(), face0.back() + 1);
>     for (u32 p0 = 0; p0 < from->cells && run.ok();) {
>       u32 p1 = p0 + 1;
>       while (p1 < from->cells && p1 - p0 < (1U << 16) &&
>              8 * std::uint64_t{face0[p1 + 1] - face0[p0]} <= kFaces &&
>              8 * (std::uint64_t{use0[p1 + 1] - use0[p0]} +
>                   std::uint64_t{vote0[face0[p1 + 1]] - vote0[face0[p0]]}) <=
>                  kOthers) {
>         ++p1;
>       }
>       if (freeform) {
>         grow<true>(run, plan, parts, exact, patches, *from, p0, p1, *next, tree);
>       } else {
>         grow<false>(run, plan, parts, exact, patches, *from, p0, p1, *next, tree);
>       }
>       p0 = p1;
>     }
>     std::swap(from, next);
>   }
>   if (run.ok()) {
>     lay_out(run, plan.deepest, tree);
>   }
> }
>
> // A solid as tables, ready to be cut into bricks.
> struct Tables {
>   Plan plan{};
>   std::vector<FaceT<double>> faces;
>   std::vector<CurveT<double>> curves;
>   std::vector<UseT<double>> uses;
>   std::vector<u32> ends;
>   // The same for float32.
>   std::vector<FaceT<float>> faces32;
>   std::vector<CurveT<float>> curves32;
>   std::vector<UseT<float>> uses32;
>   std::vector<u32> entries;  // the uses that a cell may list
>   std::vector<u32> face_at;  // by a face's name, for Fine (brick_fine.h)
>   // The freeform faces (brick_patch.h).
>   std::vector<Piece> pieces;
>   std::vector<PieceNode> piece_tree;
>   std::vector<TrimSide> trim_sides;
>   std::vector<TrimNode> trim_nodes;
>   View view{};  // all but the four arrays and the grid's level
> };
>
> // What the second look needs, with the tables wherever they were put.
> inline Fine fine_of(const Tables& t, const PartsT<double>& parts, const u32* face_at) {
>   return {parts, face_at, static_cast<u32>(t.face_at.size()), t.plan.mid,
>           2.0 * (kSame + t.plan.tolerance) + t.plan.eps};
> }
>
> // Everything, from the tables to the sides. `patches`: the pieces, where `run` can read them.
> // `view` is then complete, but for View::fine.
> template <class Exec>
> void build_all(Exec& run, const Tables& t, const Patches& patches, Tree<Exec>& tree, View& view) {
>   const bool freeform = !t.pieces.empty();  // without, the GPU's code is faster
>   typename Exec::template Array<FaceT<float>> faces32(run);
>   typename Exec::template Array<CurveT<float>> curves32(run);
>   typename Exec::template Array<UseT<float>> uses32(run);
>   typename Exec::template Array<FaceT<double>> faces(run);
>   typename Exec::template Array<CurveT<double>> curves(run);
>   typename Exec::template Array<UseT<double>> uses(run);
>   typename Exec::template Array<u32> ends(run);
>   const PartsT<float> parts{run.put(faces32, t.faces32), run.put(curves32, t.curves32),
>                             run.put(uses32, t.uses32), run.put(ends, t.ends)};
>   const PartsT<double> exact{run.put(faces, t.faces), run.put(curves, t.curves),
>                              run.put(uses, t.uses), parts.ends};
>   Level<Exec> root(run);
>   std::vector<u32> face, vote0{0}, vote;
>   for (u32 i = 0; i < t.faces.size(); ++i) {
>     const FaceT<double>& f = t.faces[i];
>     face.push_back(f.count == 0U ? i | kInBit : i);
>     for (u32 k = 0; k < f.count; ++k) {
>       vote.push_back(f.first + k);
>     }
>     vote0.push_back(static_cast<u32>(vote.size()));
>   }
>   run.put(root.place, std::vector<Place>{Place{0, 0, 0, 0}});
>   run.put(root.upper, std::vector<float>{kOff});
>   run.put(root.block, std::vector<u32>{0});
>   run.put(root.face0, std::vector<u32>{0, static_cast<u32>(face.size())});
>   run.put(root.use0, std::vector<u32>{0, static_cast<u32>(t.entries.size())});
>   run.put(root.face, face);
>   run.put(root.vote0, vote0);
>   run.put(root.vote, vote);
>   run.put(root.use, t.entries);
>   root.cells = 1;
>   if (run.ok()) {
>     build_tree(run, t.plan, parts, exact, patches, freeform, root, tree);
>   }
>   view = t.view;
>   view.patches = patches;
>   view.grid = tree.grid.data();
>   view.nodes = tree.nodes.data();
>   view.cells = tree.cells.data();
>   view.words = tree.words.data();
>   view.grid_level = tree.grid_level;
>   if (run.ok()) {
>     if (freeform) {
>       sides<true>(run, t.plan, view, tree);
>     } else {
>       sides<false>(run, t.plan, view, tree);
>     }
>   }
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[Batch]] - `contains` [EXTRACTED]
- [[CellSum]] - `contains` [EXTRACTED]
- [[FaceSum]] - `contains` [EXTRACTED]
- [[Fate]] - `contains` [EXTRACTED]
- [[Level]] - `contains` [EXTRACTED]
- [[Place_1]] - `contains` [EXTRACTED]
- [[Plan]] - `contains` [EXTRACTED]
- [[Tables]] - `contains` [EXTRACTED]
- [[Tree]] - `contains` [EXTRACTED]
- [[VoteSum]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_fine.h]] - `imports` [EXTRACTED]
- [[brick_parts.h]] - `imports` [EXTRACTED]
- [[bricks_build.cpp]] - `imports` [EXTRACTED]
- [[build_all()]] - `contains` [EXTRACTED]
- [[build_tree()]] - `contains` [EXTRACTED]
- [[centre_of()]] - `contains` [EXTRACTED]
- [[chunks()]] - `contains` [EXTRACTED]
- [[corner_of()]] - `contains` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[fine_of()]] - `contains` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[grow()_1]] - `contains` [EXTRACTED]
- [[half_of()]] - `contains` [EXTRACTED]
- [[lay_out()]] - `contains` [EXTRACTED]
- [[low()_1]] - `contains` [EXTRACTED]
- [[owners()]] - `contains` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[scan()]] - `contains` [EXTRACTED]
- [[sides()_1]] - `contains` [EXTRACTED]
- [[simulator.cpp]] - `imports` [EXTRACTED]
- [[u32]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66