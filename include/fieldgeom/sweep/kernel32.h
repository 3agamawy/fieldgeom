// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The swept solid of a tool in float32, for the processor and for the GPU (docs/specs/C2.md,
// marks 172 to 174). It is fieldgeom/sweep/sweep.h again, one stage on one move at a time and
// the same walk of the index, with every number a range of float32 that contains the exact
// number. So the answer is a range that contains the exact value of the field, as the range of
// the float64 reference does: the two ranges always meet.
//
// All rounding is that of fieldgeom/core/interval_math.h. On the GPU each end is the correctly
// rounded one. On the processor each end is one step farther out. The two therefore give ranges
// that both hold the exact value, and not the same bits.
//
// Precision. A point is kept as two float32 numbers from a centre, and so is the start of every
// move. A point and a move that are near each other are subtracted with nothing lost, wherever
// the centre is. What float32 costs is then a few steps of the size of the tool, and not of the
// size of the part.
//
// Guides. Where the least along a slanted move is, is found with plain float32 numbers. They
// only choose where to look. Every bound is made after them, with ranges.
#pragma once

#include <cmath>
#include <cstdint>

#include "fieldgeom/core/interval_math.h"

// Never a call: on the GPU what is handed to one goes through memory.
#ifndef FG_HOT
#ifdef __CUDACC__
#define FG_HOT __host__ __device__ __forceinline__
#else
#define FG_HOT inline
#endif
#endif

namespace fg::sweep::f32 {

using M = IntervalMath<float>;
using Md = IntervalMath<double>;

// A range of numbers: lo <= x <= hi.
struct F {
  float lo, hi;
};

// One stage of the tool (fieldgeom/sweep/profile.h), each number a range that contains the
// float64 one. `inner` is radius - corner and `knee` is bottom + corner, both from float64.
struct Stage {
  F radius, corner, bottom, top, inner, knee;
};
// One move. Its start is at + rest from the centre, and `span` is where it ends from there.
struct Move {
  float at[3];
  F rest[3];
  F span[3];
};
// One node of the index (fieldgeom/sweep/move_index.h). The box contains that of the float64
// node, from the centre, and `round` is not below its `round`.
struct Node {
  float lo[3];
  float hi[3];
  float round;
  std::uint32_t second, first, count;
};
// One entry: a stage on a move, with its rounded box.
struct Entry {
  float lo[3];
  float hi[3];
  float round;
  std::uint32_t move, stage;
};
// What is asked: every point within `rad` of `at`, side by side. A point has rad 0.
struct Query {
  double at[3];
  float rad[3];
  std::uint32_t pad = 0;
};
// The field over the query is between lo and hi. `move` and `stage` name the entry with the
// least upper end, the lower move and then the lower stage of several.
struct Answer {
  float lo, hi;
  std::uint32_t move, stage;
};

struct View {
  const Stage* stages = nullptr;
  const Move* moves = nullptr;
  const Node* nodes = nullptr;
  const Entry* entries = nullptr;
  std::uint32_t entry_count = 0;
  // With a block: the answer is that of the block less the swept solid, max(block, -swept).
  // The block is a box by the axes, each corner number at + rest from the centre.
  std::uint32_t has_block = 0;
  double centre[3] = {0.0, 0.0, 0.0};
  float block_at[6] = {0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F};  // low x, y, z, then high
  F block_rest[6] = {};
};

// The index is at most this deep (sweep.cpp refuses a deeper one).
inline constexpr int kStack = 64;
// Halvings of a move when the least along it is looked for. Two float32 numbers between 0 and 1
// are neighbours after 24.
inline constexpr int kHalvings = 26;
// The halving stops when the two planes it has found cannot be this far, in mm, below the
// distance anywhere between them. That is below what float32 tells apart at the size of a tool.
// It is a guide like the halving itself: no bound depends on it.
inline constexpr float kFine = 3.0e-8F;

FG_HOT float min_of(float a, float b) { return b < a ? b : a; }
FG_HOT float max_of(float a, float b) { return a < b ? b : a; }
FG_HOT float abs_of(float a) { return a < 0.0F ? -a : a; }

FG_HOT F thin(float x) { return {x, x}; }
FG_HOT F add(F a, F b) { return {M::add_down(a.lo, b.lo), M::add_up(a.hi, b.hi)}; }
FG_HOT F sub(F a, F b) { return {M::sub_down(a.lo, b.hi), M::sub_up(a.hi, b.lo)}; }
FG_HOT F mul(F a, F b) {
  const M::B r = M::mul({a.lo, a.hi}, {b.lo, b.hi});
  return {r.lo, r.hi};
}
FG_HOT F div(F a, F b) {
  const M::B r = M::div({a.lo, a.hi}, {b.lo, b.hi});
  return {r.lo, r.hi};
}
FG_HOT F sqr(F a) {
  if (a.lo >= 0.0F) return {M::mul_down(a.lo, a.lo), M::mul_up(a.hi, a.hi)};
  if (a.hi <= 0.0F) return {M::mul_down(a.hi, a.hi), M::mul_up(a.lo, a.lo)};
  return {0.0F, max_of(M::mul_up(a.lo, a.lo), M::mul_up(a.hi, a.hi))};
}
FG_HOT F root(F a) {
  const M::B r = M::sqrt({a.lo, a.hi});
  return {r.lo, r.hi};
}
FG_HOT F neg(F a) { return {-a.hi, -a.lo}; }
FG_HOT F least(F a, F b) { return {min_of(a.lo, b.lo), min_of(a.hi, b.hi)}; }
FG_HOT F most(F a, F b) { return {max_of(a.lo, b.lo), max_of(a.hi, b.hi)}; }
FG_HOT F hull(F a, F b) { return {min_of(a.lo, b.lo), max_of(a.hi, b.hi)}; }
FG_HOT bool is_zero(F a) { return a.lo == 0.0F && a.hi == 0.0F; }
FG_HOT float mid(F a) { return 0.5F * a.lo + 0.5F * a.hi; }

// A float32 range that contains [lo, hi]. A double that is not a float32 number is within half
// a step of the one it is turned into, and half a step is at most 2^-24 of that number.
FG_HOT F narrow(double lo, double hi) {
  const float a = static_cast<float>(lo);
  const float b = static_cast<float>(hi);
  constexpr float kLeast = 0x1p-149F;  // the smallest float32 number above 0
  F out;
  out.lo = static_cast<double>(a) <= lo
               ? a
               : M::sub_down(a, max_of(M::mul_up(abs_of(a), 0x1p-24F), kLeast));
  out.hi = static_cast<double>(b) >= hi
               ? b
               : M::add_up(b, max_of(M::mul_up(abs_of(b), 0x1p-24F), kLeast));
  return out;
}

// Where the query is, from the centre: hi + lo on each axis, `lo` with the width of the query
// in it. `all` is the same as one range, for the boxes.
struct Where {
  float hi[3];
  F lo[3];
  F all[3];
};
FG_HOT Where where(const View& v, const Query& q) {
  Where w;
  for (int i = 0; i < 3; ++i) {
    const Md::B d = Md::sub({q.at[i], q.at[i]}, {v.centre[i], v.centre[i]});
    w.hi[i] = static_cast<float>(d.lo);
    const double from = static_cast<double>(w.hi[i]);
    const F rest = narrow(Md::sub_down(d.lo, from), Md::sub_up(d.hi, from));
    w.lo[i] =
        q.rad[i] > 0.0F ? F{M::sub_down(rest.lo, q.rad[i]), M::add_up(rest.hi, q.rad[i])} : rest;
    w.all[i] = {M::add_down(w.hi[i], w.lo[i].lo), M::add_up(w.hi[i], w.lo[i].hi)};
  }
  return w;
}
// The query less a place that is at + rest from the centre.
FG_HOT F from_place(const Where& w, int i, float at, F rest) {
  return add(sub(thin(w.hi[i]), thin(at)), sub(w.lo[i], rest));
}

// fieldgeom/sweep/profile.h, stage_distance().
FG_HOT F below_top(const Stage& s, F r, F at) {
  const F zero = thin(0.0F);
  const F qx = sub(r, s.inner);
  const F qy = sub(s.knee, at);
  const F strip =
      sub(add(root(add(sqr(most(qx, zero)), sqr(most(qy, zero)))), least(most(qx, qy), zero)),
          s.corner);
  return most(strip, sub(at, s.top));
}
FG_HOT F above_top(const Stage& s, F r, F at) {
  const F zero = thin(0.0F);
  return root(add(sqr(most(sub(r, s.radius), zero)), sqr(most(sub(at, s.top), zero))));
}
FG_HOT F stage_distance(const Stage& s, F r, F z) {
  if (z.hi <= s.top.lo) return below_top(s, r, z);
  if (z.lo >= s.top.hi) return above_top(s, r, z);
  const F lower{z.lo, min_of(z.hi, s.top.hi)};
  const F upper{max_of(z.lo, s.top.lo), z.hi};
  return hull(below_top(s, r, lower), above_top(s, r, upper));
}

// stage_slope(): the way in which the distance grows, from plain numbers. A guide only.
struct Slope {
  float r, z;
};
FG_HOT Slope stage_slope(const Stage& s, float r, float z) {
  const float radius = mid(s.radius);
  const float corner = mid(s.corner);
  const float top = mid(s.top);
  if (z > top) {
    const float dr = max_of(r - radius, 0.0F);
    const float dz = z - top;
    const float len = sqrtf(dr * dr + dz * dz);
    return len > 0.0F ? Slope{dr / len, dz / len} : Slope{0.0F, 1.0F};
  }
  const float qx = r - (radius - corner);
  const float qy = (mid(s.bottom) + corner) - z;
  const float ox = max_of(qx, 0.0F);
  const float oy = max_of(qy, 0.0F);
  const float out = sqrtf(ox * ox + oy * oy);
  const float strip = out + min_of(max_of(qx, qy), 0.0F) - corner;
  if (z - top > strip) return {0.0F, 1.0F};
  if (out > 0.0F) return {ox / out, -oy / out};
  return qx > qy ? Slope{1.0F, 0.0F} : Slope{0.0F, -1.0F};
}

// stage_support(): how far the stage reaches in the direction (nr, nz).
FG_HOT F stage_support(const Stage& s, F nr, F nz) {
  const F up = add(mul(nr, s.radius), mul(nz, s.top));
  const F down =
      add(add(mul(nr, s.inner), mul(nz, s.knee)), mul(s.corner, root(add(sqr(nr), sqr(nz)))));
  if (nz.lo >= 0.0F) return up;
  if (nz.hi <= 0.0F) return down;
  return hull(up, down);
}

// The distance of the stage at q - t m.
FG_HOT F along_move(const Stage& s, const F* q, const F* m, F t) {
  const F x = sub(q[0], mul(t, m[0]));
  const F y = sub(q[1], mul(t, m[1]));
  return stage_distance(s, root(add(sqr(x), sqr(y))), sub(q[2], mul(t, m[2])));
}

// A move across the axis: the least distance from the axis over the move, in closed form.
FG_HOT bool level(const F* q, const F* m, F& r) {
  if (is_zero(m[0]) && is_zero(m[1])) {
    r = root(add(sqr(q[0]), sqr(q[1])));
    return true;
  }
  const F len = root(add(sqr(m[0]), sqr(m[1])));
  if (!(len.lo > 0.0F)) return false;
  const F along = div(add(mul(q[0], m[0]), mul(q[1], m[1])), len);
  const F across = div(sub(mul(q[0], m[1]), mul(q[1], m[0])), len);
  const F past = most(thin(0.0F), most(neg(along), sub(along, len)));
  r = root(add(sqr(across), sqr(past)));
  return true;
}

struct V3 {
  float x, y, z;
};
FG_HOT V3 normal_at(const Stage& s, V3 q, V3 m, float t) {
  const float x = q.x - t * m.x;
  const float y = q.y - t * m.y;
  const float r = sqrtf(x * x + y * y);
  const Slope sl = stage_slope(s, r, q.z - t * m.z);
  return r > 0.0F ? V3{sl.r * x / r, sl.r * y / r, sl.z} : V3{sl.r, 0.0F, sl.z};
}

// The plane that the stage lies behind at every place of the move, as a line in t: at the place
// t nothing of the query is nearer to the stage than at0 - t * fall.
struct Behind {
  F at0, fall;
  bool ok;
};
FG_HOT Behind behind(const Stage& s, const F* q, const F* m, V3 n) {
  Behind out{thin(0.0F), thin(0.0F), false};
  const F nx = thin(n.x);
  const F ny = thin(n.y);
  const F nz = thin(n.z);
  const F flat = add(sqr(nx), sqr(ny));
  const F len = root(add(flat, sqr(nz)));
  if (!(len.lo > 0.0F) || !(len.hi < M::kInfinity)) return out;
  out.at0 = div(
      sub(add(add(mul(nx, q[0]), mul(ny, q[1])), mul(nz, q[2])), stage_support(s, root(flat), nz)),
      len);
  out.fall = div(add(add(mul(nx, m[0]), mul(ny, m[1])), mul(nz, m[2])), len);
  out.ok = true;
  return out;
}

// Any straight move that is not level (sweep.cpp, LinearMoveSweep::planes).
FG_HOT F planes(const Stage& s, const F* q, const F* m) {
  const V3 q0{mid(q[0]), mid(q[1]), mid(q[2])};
  const V3 m0{mid(m[0]), mid(m[1]), mid(m[2])};
  float a = 0.0F;
  float b = 1.0F;
  V3 na = normal_at(s, q0, m0, a);
  V3 nb = normal_at(s, q0, m0, b);
  float fa = na.x * m0.x + na.y * m0.y + na.z * m0.z;  // above 0: falling as t grows
  float fb = nb.x * m0.x + nb.y * m0.y + nb.z * m0.z;
  float weight = 1.0F;  // of the plane at a
  if (!(fa > 0.0F)) {
    b = a;
    nb = na;
  } else if (!(fb < 0.0F)) {
    a = b;
    na = nb;
  } else {
    for (int round = 0; round < kHalvings; ++round) {
      const float half = 0.5F * a + 0.5F * b;
      if (!(a < half && half < b)) break;
      const V3 n = normal_at(s, q0, m0, half);
      const float f = n.x * m0.x + n.y * m0.y + n.z * m0.z;
      if (f > 0.0F) {
        a = half;
        na = n;
        fa = f;
      } else if (f < 0.0F) {
        b = half;
        nb = n;
        fb = f;
      } else {
        a = half;
        b = half;
        na = n;
        nb = n;
        break;
      }
      // Between a and b the distance is above both planes and below the chord. The two are
      // nowhere farther apart than this.
      if (fa * -fb * (b - a) < kFine * (fa - fb)) break;
    }
    if (a < b) {
      weight = min_of(max_of(-fb / (fa - fb), 0.0F), 1.0F);
      if (!(weight >= 0.0F)) weight = 0.5F;  // not a number: any weight gives a true bound
    }
  }
  float hi = along_move(s, q, m, thin(a)).hi;
  if (a < b) hi = min_of(hi, along_move(s, q, m, thin(b)).hi);
  const F zero = thin(0.0F);
  const Behind pa = behind(s, q, m, na);
  float lo = -M::kInfinity;
  if (a < b) {
    const Behind pb = behind(s, q, m, nb);
    if (pa.ok && pb.ok) {
      const F wa = thin(weight);
      const F wb = sub(thin(1.0F), wa);
      lo = sub(add(mul(wa, pa.at0), mul(wb, pb.at0)),
               most(zero, add(mul(wa, pa.fall), mul(wb, pb.fall))))
               .lo;
    }
  } else if (pa.ok) {
    lo = sub(pa.at0, most(zero, pa.fall)).lo;
  }
  if (!(lo > -M::kInfinity)) {
    lo = along_move(s, q, m, F{0.0F, 1.0F}).lo;
  }
  return {min_of(lo, hi), hi};
}

// One stage on one move: the least distance over the move.
FG_HOT F one_move(const Stage& s, const F* q, const F* m) {
  F r;
  if (is_zero(m[2]) && level(q, m, r)) {
    return stage_distance(s, r, q[2]);
  }
  return planes(s, q, m);
}

// What a rounded box says at least (sweep.cpp, away()): the signed distance to any convex
// thing within `round` of the box is not below this. Outside the box from the distance to it,
// in the box from how deep the query is in it at most.
FG_HOT float away(const float* lo, const float* hi, float round, const Where& w) {
  float sum = 0.0F;
  float deep = -M::kInfinity;
  for (int i = 0; i < 3; ++i) {
    const float side = max_of(M::sub_down(lo[i], w.all[i].hi), M::sub_down(w.all[i].lo, hi[i]));
    const float gap = max_of(0.0F, side);
    deep = max_of(deep, side);
    sum = M::add_down(sum, M::mul_down(gap, gap));
  }
  const float d = sum > 0.0F ? M::sqrt_down(sum) : 0.0F;
  return M::sub_down(d > 0.0F ? d : deep, round);
}

FG_HOT void take(const View& v, const Where& w, const Entry& e, float near, Answer& best) {
  const Move mv = v.moves[e.move];
  const Stage s = v.stages[e.stage];
  F q[3];
  for (int i = 0; i < 3; ++i) {
    q[i] = from_place(w, i, mv.at[i], mv.rest[i]);
  }
  const F g = one_move(s, q, mv.span);
  const float lo = max_of(g.lo, near);
  const float hi = max_of(lo, g.hi);
  if (hi < best.hi ||
      (hi == best.hi && (e.move < best.move || (e.move == best.move && e.stage < best.stage)))) {
    best.move = e.move;
    best.stage = e.stage;
  }
  best.lo = min_of(best.lo, lo);
  best.hi = min_of(best.hi, hi);
}

// The signed distance to the block, exact for a box.
FG_HOT F block_distance(const View& v, const Where& w) {
  const F zero = thin(0.0F);
  F out = zero;
  F in = thin(-M::kInfinity);
  for (int i = 0; i < 3; ++i) {
    const F d = most(neg(from_place(w, i, v.block_at[i], v.block_rest[i])),
                     from_place(w, i, v.block_at[i + 3], v.block_rest[i + 3]));
    out = add(out, sqr(most(d, zero)));
    in = most(in, d);
  }
  return add(root(out), least(in, zero));
}

// The field over the query. `every`: every entry is asked, in the order of the index, to check
// that the walk leaves out nothing that matters. The two give the same bits.
FG_HOT Answer answer(const View& v, const Query& query, bool every) {
  const Where w = where(v, query);
  Answer best{M::kInfinity, M::kInfinity, 0U, 0U};
  // A query that float32 cannot hold: nothing is known.
  for (int i = 0; i < 3; ++i) {
    if (!(abs_of(w.hi[i]) < M::kInfinity) || !(w.all[i].lo <= w.all[i].hi)) {
      return {-M::kInfinity, M::kInfinity, 0U, 0U};
    }
  }
  bool cut_short = false;
  if (every) {
    for (std::uint32_t i = 0; i < v.entry_count; ++i) {
      const Entry e = v.entries[i];
      take(v, w, e, away(e.lo, e.hi, e.round, w), best);
    }
  } else {
    struct Item {
      std::uint32_t node;
      float near;
    };
    Item stack[kStack];
    int top = 0;
    stack[top++] = {0U, away(v.nodes[0].lo, v.nodes[0].hi, v.nodes[0].round, w)};
    while (top > 0) {
      const Item it = stack[--top];
      if (it.near > best.hi) continue;
      const Node n = v.nodes[it.node];
      if (n.count > 0U) {
        for (std::uint32_t i = n.first; i < n.first + n.count; ++i) {
          const Entry e = v.entries[i];
          const float near = away(e.lo, e.hi, e.round, w);
          if (near > best.hi) continue;
          take(v, w, e, near, best);
        }
        continue;
      }
      if (top + 2 > kStack) {
        cut_short = true;  // cannot be: the index is not that deep. If it is, no lower end
        continue;
      }
      const std::uint32_t one = it.node + 1U;
      const std::uint32_t two = n.second;
      const float near_one = away(v.nodes[one].lo, v.nodes[one].hi, v.nodes[one].round, w);
      const float near_two = away(v.nodes[two].lo, v.nodes[two].hi, v.nodes[two].round, w);
      // The nearer branch is walked first: it is put on last.
      if (near_one <= near_two) {
        stack[top++] = {two, near_two};
        stack[top++] = {one, near_one};
      } else {
        stack[top++] = {one, near_one};
        stack[top++] = {two, near_two};
      }
    }
  }
  if (cut_short) best.lo = -M::kInfinity;
  if (v.has_block != 0U) {
    const F f = most(block_distance(v, w), F{-best.hi, -best.lo});
    best.lo = f.lo;
    best.hi = f.hi;
  }
  return best;
}

}  // namespace fg::sweep::f32
