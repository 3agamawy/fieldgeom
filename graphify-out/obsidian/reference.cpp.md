---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# reference.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/eval/reference.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp) · 397 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `a56fe08aa` · Assemblies: a solid that is certainly farther is not asked
- 2026-12-09 · `9c95cc1c6` · Share the processor's points over its threads a few at a time
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part
- 2026-12-06 · `54f041186` · eval: a witness completes a value only on a known side
- 2026-12-05 · `2a1153101` · eval: the reference evaluator (P2 criteria 3 to 6)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The CPU reference backend. It runs the tape on intervals and keeps, for every position, two
// facts about the true signed distance d of the shape that position stands for:
//
//   lower_ok   d >= f.lo()        upper_ok   d <= f.hi()
//
// where f is the interval that contains the value of the min/max expression. A leaf that is an
// exact distance sets both. The operators then follow from what is true of any shapes A and B:
//
//   union         d <= min(dA, dB) everywhere, with equality outside both
//   intersection  d >= max(dA, dB) everywhere, with equality inside both
//   complement    d = -dA
//   grow by r     d <= dA - r everywhere, with equality where dA > r   (shrink: the mirror image)
//
// So the facts are decided per query, not per graph: at a point outside both parts of a union
// both facts hold and the value is exact, inside it only upper_ok survives. The witness check
// (docs/ARCHITECTURE.md, section 6.2) can then supply the missing side.
```

> [!abstract]- Full source (397 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The CPU reference backend. It runs the tape on intervals and keeps, for every position, two
> // facts about the true signed distance d of the shape that position stands for:
> //
> //   lower_ok   d >= f.lo()        upper_ok   d <= f.hi()
> //
> // where f is the interval that contains the value of the min/max expression. A leaf that is an
> // exact distance sets both. The operators then follow from what is true of any shapes A and B:
> //
> //   union         d <= min(dA, dB) everywhere, with equality outside both
> //   intersection  d >= max(dA, dB) everywhere, with equality inside both
> //   complement    d = -dA
> //   grow by r     d <= dA - r everywhere, with equality where dA > r   (shrink: the mirror image)
> //
> // So the facts are decided per query, not per graph: at a point outside both parts of a union
> // both facts hold and the value is exact, inside it only upper_ok survives. The witness check
> // (docs/ARCHITECTURE.md, section 6.2) can then supply the missing side.
> #include <algorithm>
> #include <atomic>
> #include <cmath>
> #include <limits>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::eval {
> namespace {
>
> using compile::Instr;
> using compile::LeafSample;
> using compile::Op;
> using compile::Program;
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
>
> struct Slot {
>   Interval f;
>   bool lower_ok = false;
>   bool upper_ok = false;
>   std::uint32_t winner = 0;  // the leaf that decides the value
>   bool took_b = false;       // Min and Max: the winner is under operand b
>   bool flipped = false;      // an odd number of Neg between the winner and here
> };
>
> // A later operand wins only when it is certainly smaller (for max: larger). Values that the
> // arithmetic cannot tell apart are a tie, and a tie keeps the lower leaf.
> Slot min_of(const Slot& a, const Slot& b) {
>   Slot s;
>   s.f = min(a.f, b.f);
>   s.upper_ok = a.f.hi() < b.f.hi()
>                    ? a.upper_ok
>                    : (b.f.hi() < a.f.hi() ? b.upper_ok : (a.upper_ok || b.upper_ok));
>   s.lower_ok = a.lower_ok && b.lower_ok && s.f.lo() > 0.0;
>   s.took_b = b.f.hi() < a.f.lo();
>   const Slot& w = s.took_b ? b : a;
>   s.winner = w.winner;
>   s.flipped = w.flipped;
>   return s;
> }
> Slot max_of(const Slot& a, const Slot& b) {
>   Slot s;
>   s.f = max(a.f, b.f);
>   s.lower_ok = a.f.lo() > b.f.lo()
>                    ? a.lower_ok
>                    : (b.f.lo() > a.f.lo() ? b.lower_ok : (a.lower_ok || b.lower_ok));
>   s.upper_ok = a.upper_ok && b.upper_ok && s.f.hi() < 0.0;
>   s.took_b = b.f.lo() > a.f.hi();
>   const Slot& w = s.took_b ? b : a;
>   s.winner = w.winner;
>   s.flipped = w.flipped;
>   return s;
> }
> Slot neg_of(const Slot& a) {
>   Slot s = a;
>   s.f = -a.f;
>   s.lower_ok = a.upper_ok;
>   s.upper_ok = a.lower_ok;
>   s.flipped = !a.flipped;
>   s.took_b = false;
>   return s;
> }
> Slot offset_of(const Slot& a, const Interval& r) {
>   Slot s = a;
>   s.f = a.f - r;
>   s.took_b = false;
>   if (r.lo() > 0.0) {
>     s.lower_ok = a.lower_ok && s.f.lo() > 0.0;
>   } else {
>     s.upper_ok = a.upper_ok && s.f.hi() < 0.0;
>   }
>   return s;
> }
>
> // Runs the tape. `leaf` gives what is known of one leaf, at a point or over a box.
> template <class LeafFn>
> void run(const Program& program, std::vector<Slot>& slots, LeafFn&& leaf) {
>   slots.resize(program.tape.size());
>   for (std::size_t i = 0; i < program.tape.size(); ++i) {
>     const Instr& in = program.tape[i];
>     switch (in.op) {
>       case Op::Leaf:
>         slots[i] = leaf(in.a);
>         break;
>       case Op::Min:
>         slots[i] = min_of(slots[in.a], slots[in.b]);
>         break;
>       case Op::Max:
>         slots[i] = max_of(slots[in.a], slots[in.b]);
>         break;
>       case Op::Neg:
>         slots[i] = neg_of(slots[in.a]);
>         break;
>       case Op::Offset:
>         slots[i] = offset_of(slots[in.a], in.c);
>         break;
>       case Op::MinRange:
>       case Op::MaxRange:
>         // Reserved: nothing emits these yet. Until then they say that nothing is known.
>         slots[i] = Slot{};
>         slots[i].f = Interval::entire();
>         break;
>     }
>   }
> }
>
> // Scratch space, so that a batch does not allocate per point.
> struct Scratch {
>   std::vector<LeafSample> samples;
>   std::vector<Slot> at_point;
>   std::vector<Slot> over_box;
>   std::vector<double> away;  // by leaf: away_from()
> };
>
> // Nothing but a union: of such a program, as of an assembly, a leaf that is certainly farther than
> // another one need not be asked.
> bool only_unions(const Program& program) {
>   return std::all_of(program.tape.begin(), program.tape.end(),
>                      [](const Instr& i) { return i.op == Op::Leaf || i.op == Op::Min; });
> }
>
> // What a solid would state at least of every point of `q`, told from its box alone: above 0, all
> // of `q` is certainly outside it. 0 when the box does not tell.
> double away_from(const Program& program, const compile::Leaf& leaf, const IVec3& q) {
>   if (leaf.kind != compile::LeafKind::FaceSet || !leaf.bounds.is_finite()) {
>     return 0.0;
>   }
>   const brep::FaceSetInfo& solid = program.face_sets[leaf.resource]->info();
>   if (!solid.closed || solid.crossing || solid.bound_only != 0 || solid.unbounded != 0) {
>     return 0.0;  // it may have more to say than how far it is
>   }
>   const Interval at[3] = {q.x, q.y, q.z};
>   const double lo[3] = {leaf.bounds.lo.x, leaf.bounds.lo.y, leaf.bounds.lo.z};
>   const double hi[3] = {leaf.bounds.hi.x, leaf.bounds.hi.y, leaf.bounds.hi.z};
>   double sum = 0.0;
>   double reach = 1.0;
>   for (int i = 0; i < 3; ++i) {
>     const double d = std::max({0.0, lo[i] - at[i].hi(), at[i].lo() - hi[i]});
>     sum += d * d;
>     reach += std::max({-lo[i], hi[i], -at[i].lo(), at[i].hi()});
>   }
>   // Less what its answer is widened by for the gaps of its file and for rounding.
>   const double less = 4.0 * solid.tolerance * leaf.place.stretch.hi() + 1e-11 * reach;
>   const double away = std::sqrt(sum) - less;
>   return away > 0.0 ? away : 0.0;
> }
>
> // The slot of a solid that was not asked: no surface of it is nearer than `away`, above 0.
> Slot farther(std::uint32_t leaf, double away) {
>   Slot s;
>   s.f = Interval(away, kInf);
>   s.lower_ok = true;
>   s.winner = leaf;
>   return s;
> }
>
> // Is the surface point in `q` (a point of the winning leaf's surface) on the surface of the whole
> // shape? Yes when, on the way from that leaf up to the root, every other operand of a union is
> // certainly outside at q and every other operand of an intersection certainly inside: then near q
> // the whole shape and the leaf are the same. A tie, as where two parts touch, fails.
> bool witness(const Program& program, Scratch& scratch, const IVec3& q, bool unions) {
>   run(program, scratch.over_box, [&](std::uint32_t leaf) {
>     // Of a union only whether the others are outside counts.
>     if (const double away = unions ? away_from(program, program.leaves[leaf], q) : 0.0;
>         away > 0.0) {
>       return farther(leaf, away);
>     }
>     const compile::LeafRange r = compile::leaf_range(program, leaf, q);
>     Slot s;
>     s.f = r.value;
>     s.lower_ok = r.lower_ok;
>     s.upper_ok = r.upper_ok;
>     s.winner = leaf;
>     return s;
>   });
>   std::size_t i = program.tape.size() - 1;
>   for (;;) {
>     const Instr& in = program.tape[i];
>     const bool took_b = scratch.at_point[i].took_b;
>     switch (in.op) {
>       case Op::Leaf:
>         return true;
>       case Op::Neg:
>         i = in.a;
>         break;
>       case Op::Min: {
>         const Slot& other = scratch.over_box[took_b ? in.a : in.b];
>         if (!(other.lower_ok && other.f.lo() > 0.0)) {
>           return false;
>         }
>         i = took_b ? in.b : in.a;
>         break;
>       }
>       case Op::Max: {
>         const Slot& other = scratch.over_box[took_b ? in.a : in.b];
>         if (!(other.upper_ok && other.f.hi() < 0.0)) {
>           return false;
>         }
>         i = took_b ? in.b : in.a;
>         break;
>       }
>       case Op::Offset:
>       case Op::MinRange:
>       case Op::MaxRange:
>         return false;  // an offset moves the surface away from the leaf's
>     }
>   }
> }
>
> Detail evaluate_with(const Program& program, const Vec3& p, const EvalOptions& options,
>                      bool want_closest, Scratch& scratch) {
>   Detail out;
>   out.field = Interval::entire();
>   out.distance = Interval::entire();
>   out.sample.error_bound = kInf;
>   if (program.tape.empty()) {
>     return out;
>   }
>   scratch.samples.resize(program.leaves.size());
>   const bool unions =
>       !options.every_solid && program.leaves.size() > 1 && is_finite(p) && only_unions(program);
>   double nearest = kInf;  // the surface of one that was asked is no farther than this
>   std::size_t first = program.leaves.size();
>   const auto ask = [&](std::uint32_t leaf) {
>     const LeafSample& sample = scratch.samples[leaf] = compile::leaf_eval(program, leaf, p);
>     nearest = sample.upper_ok ? std::min(nearest, sample.value.hi()) : nearest;
>   };
>   if (unions) {
>     // First the one whose box is nearest: then most of the others are certainly farther.
>     scratch.away.resize(program.leaves.size());
>     first = 0;
>     for (std::uint32_t leaf = 0; leaf < program.leaves.size(); ++leaf) {
>       scratch.away[leaf] = away_from(program, program.leaves[leaf], IVec3(p));
>       first = scratch.away[leaf] < scratch.away[first] ? leaf : first;
>     }
>     ask(static_cast<std::uint32_t>(first));
>   }
>   run(program, scratch.at_point, [&](std::uint32_t leaf) {
>     if (unions && scratch.away[leaf] > std::max(nearest, 0.0)) {
>       return farther(leaf, scratch.away[leaf]);
>     }
>     if (leaf != first) {
>       ask(leaf);
>     }
>     const LeafSample& sample = scratch.samples[leaf];
>     Slot s;
>     s.f = sample.value;
>     s.lower_ok = sample.lower_ok;
>     s.upper_ok = sample.upper_ok;
>     s.winner = leaf;
>     return s;
>   });
>   const Slot root = scratch.at_point.back();
>   const LeafSample& win = scratch.samples[root.winner];
>
>   double lo = root.lower_ok ? root.f.lo() : -kInf;
>   double hi = root.upper_ok ? root.f.hi() : kInf;
>   const bool two_sided = std::isfinite(lo) && std::isfinite(hi);
>   if (options.certify != Certify::None && win.has_closest && (!two_sided || want_closest) &&
>       witness(program, scratch, win.closest, unions)) {
>     // A point of the surface is this near, so the surface is no farther, on either side. That
>     // completes the value only on the side the point is known to be on (section 6.2 of
>     // ARCHITECTURE.md), or where the winning leaf finds the point on its own surface, which has
>     // no side to know. A known end that leaves both signs open, as beside a face that is not
>     // evaluated, would otherwise become "0, give or take the reach": certified, and saying
>     // nothing. A value that was two-sided already is left as it is, so that asking for the
>     // closest point never changes the value.
>     const bool side_known = (std::isfinite(lo) && lo >= 0.0) || (std::isfinite(hi) && hi <= 0.0);
>     const bool on_winner = win.lower_ok && win.upper_ok && win.value.contains(0.0);
>     if (!two_sided && (side_known || on_winner)) {
>       const double reach = norm(IVec3(p) - win.closest).hi();
>       lo = std::max(lo, -reach);
>       hi = std::min(hi, reach);
>     }
>     out.has_closest = true;
>     out.closest = win.closest;
>   }
>
>   Sample& s = out.sample;
>   out.field = root.f;
>   s.value = root.f.mid();
>   s.status = Status::Unknown;
>   if (lo <= hi) {
>     out.distance = Interval(lo, hi);
>     const bool outside = root.lower_ok && root.f.lo() > 0.0;
>     const bool inside = root.upper_ok && root.f.hi() < 0.0;
>     const bool at_surface = (root.lower_ok || root.upper_ok) && root.f.contains(0.0);
>     if (std::isfinite(lo) && std::isfinite(hi)) {
>       s.status = Status::Certified;
>       s.value = out.distance.mid();
>       s.error_bound = out.distance.rad();
>     } else if (outside || inside || at_surface) {
>       s.status = Status::BoundOnly;
>       s.error_bound = root.f.rad();
>     }
>   }
>   if (options.gradient) {
>     s.gradient = root.flipped ? -win.gradient : win.gradient;
>   }
>   s.patch = compile::patch_of(program.leaves[root.winner], win.face);
>   return out;
> }
>
> class Reference final : public Evaluator {
>  public:
>   Reference(std::shared_ptr<const Program> program, unsigned threads)
>       : program_(std::move(program)), threads_(std::max(1U, threads)) {}
>
>   void eval(std::span<const Vec3> points, const EvalOptions& options,
>             std::span<Sample> out) const override {
>     const std::size_t n = std::min(points.size(), out.size());
>     // The threads take a few points at a time until none are left, so that one that met slow
>     // points does not keep the others waiting. A point's result depends on nothing but the point,
>     // so how the batch is shared cannot change it.
>     constexpr std::size_t kFew = 16;
>     const std::size_t parts =
>         std::min<std::size_t>(threads_, std::max<std::size_t>((n + kFew - 1) / kFew, 1));
>     std::atomic<std::size_t> next{0};
>     const auto work = [&] {
>       Scratch scratch;
>       for (std::size_t from = next.fetch_add(kFew); from < n; from = next.fetch_add(kFew)) {
>         for (std::size_t i = from; i < std::min(n, from + kFew); ++i) {
>           out[i] = evaluate_with(*program_, points[i], options, false, scratch).sample;
>         }
>       }
>     };
>     std::vector<std::thread> pool;
>     for (std::size_t part = 1; part < parts; ++part) {
>       pool.emplace_back(work);
>     }
>     work();
>     for (std::thread& t : pool) {
>       t.join();
>     }
>   }
>
>   void range(std::span<const Box3> boxes, std::span<Range> out) const override {
>     const std::size_t n = std::min(boxes.size(), out.size());
>     for (std::size_t i = 0; i < n; ++i) {
>       const Interval r = field_range(*program_, IVec3(boxes[i]));
>       out[i] = {r.lo(), r.hi()};
>     }
>   }
>
>  private:
>   std::shared_ptr<const Program> program_;
>   unsigned threads_;
> };
>
> }  // namespace
>
> Detail evaluate(const Program& program, const Vec3& p, const EvalOptions& options) {
>   Scratch scratch;
>   return evaluate_with(program, p, options, true, scratch);
> }
>
> Interval field_range(const Program& program, const IVec3& box) {
>   if (program.tape.empty()) {
>     return Interval::entire();
>   }
>   std::vector<Slot> slots;
>   run(program, slots, [&](std::uint32_t leaf) {
>     Slot s;
>     s.f = compile::leaf_range(program, leaf, box).value;
>     return s;
>   });
>   return slots.back().f;
> }
>
> std::unique_ptr<Evaluator> make_reference_evaluator(std::shared_ptr<const Program> program,
>                                                     unsigned threads) {
>   return std::make_unique<Reference>(std::move(program), threads);
> }
>
> }  // namespace fg::eval
> ```
<!-- context:end -->

## Connections
- [[Reference]] - `contains` [EXTRACTED]
- [[Scratch]] - `contains` [EXTRACTED]
- [[Slot_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[away_from()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[evaluate()_4]] - `contains` [EXTRACTED]
- [[evaluate_with()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[farther()]] - `contains` [EXTRACTED]
- [[field_range()]] - `contains` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[make_reference_evaluator()]] - `contains` [EXTRACTED]
- [[max_of()_1]] - `contains` [EXTRACTED]
- [[min_of()_1]] - `contains` [EXTRACTED]
- [[neg_of()]] - `contains` [EXTRACTED]
- [[offset_of()]] - `contains` [EXTRACTED]
- [[only_unions()]] - `contains` [EXTRACTED]
- [[run()_6]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[witness()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51