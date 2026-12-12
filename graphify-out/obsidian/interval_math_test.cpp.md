---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# interval_math_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/interval_math_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp) · 398 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// docs/specs/STEPS_1_TO_7.md, step #3 (marks 71 and 72): the one place that rounds outward
// (fieldgeom/core/interval_math.h), on the processor and on the GPU.
//
// An end of a result is checked against the exact result, not against a wider type: the exact sum
// is the rounded sum and what it left (two-sum), the exact product is the rounded product and
// what it left (one fused multiply-add), and for a quotient and a root the sign of what is left
// says on which side of the rounded one the exact one lies.
```

> [!abstract]- Full source (398 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // docs/specs/STEPS_1_TO_7.md, step #3 (marks 71 and 72): the one place that rounds outward
> // (fieldgeom/core/interval_math.h), on the processor and on the GPU.
> //
> // An end of a result is checked against the exact result, not against a wider type: the exact sum
> // is the rounded sum and what it left (two-sum), the exact product is the rounded product and
> // what it left (one fused multiply-add), and for a quotient and a root the sign of what is left
> // says on which side of the rounded one the exact one lies.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdint>
> #include <cstdio>
> #include <limits>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/interval_math.h"
> #include "fieldgeom/gpu/interval_probe.h"
>
> namespace {
>
> using fg::gpu::IntervalOp;
>
> template <class R>
> using B = fg::Bounds<R>;
>
> template <class R>
> R below(R x) {
>   return std::nextafter(x, -std::numeric_limits<R>::infinity());
> }
> template <class R>
> R above(R x) {
>   return std::nextafter(x, std::numeric_limits<R>::infinity());
> }
>
> // The exact result of one operation on two numbers, as the two floats next to it: the largest one
> // that is not above it, and the smallest one that is not below it. `known`: false where the exact
> // result cannot be told this way (an overflow, or a remainder too small to be a float).
> template <class R>
> struct Exact {
>   R down = 0;
>   R up = 0;
>   bool known = false;
> };
>
> template <class R>
> bool usable(R x) {
>   return std::isfinite(x) && (x == R(0) || std::fabs(x) >= std::numeric_limits<R>::min());
> }
>
> // `rounded` is the operation rounded to nearest, `left` has the sign of (exact - rounded).
> template <class R>
> Exact<R> around(R rounded, R left) {
>   if (!usable(rounded) || !std::isfinite(left)) return {};
>   if (left == R(0)) return {rounded, rounded, true};
>   return left > R(0) ? Exact<R>{rounded, above(rounded), true}
>                      : Exact<R>{below(rounded), rounded, true};
> }
>
> template <class R>
> Exact<R> exact(IntervalOp op, R x, R y) {
>   switch (op) {
>     case IntervalOp::Add:
>     case IntervalOp::Sub: {
>       if (op == IntervalOp::Sub) y = -y;
>       const R s = x + y;
>       const R x1 = s - y;
>       const R left = (x - x1) + (y - (s - x1));  // two-sum: x + y == s + left, exactly
>       return around(s, left);
>     }
>     case IntervalOp::Mul: {
>       if (x == R(0) || y == R(0)) return {R(0), R(0), true};
>       const R p = x * y;
>       const R left = std::fma(x, y, -p);  // x * y == p + left, exactly
>       // A product so small that what it leaves is no float cannot be told this way.
>       if (!usable(p) ||
>           std::fabs(p) < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
>         return {};
>       }
>       return around(p, left);
>     }
>     case IntervalOp::Div: {
>       const R q = x / y;
>       if (!usable(q) || !usable(x) ||
>           std::fabs(x) < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
>         return {};
>       }
>       const R r = std::fma(-q, y, x);  // x - q * y, exactly: the exact quotient is q + r / y
>       return around(q, (r > R(0)) == (y > R(0)) ? std::fabs(r) : -std::fabs(r));
>     }
>     case IntervalOp::Sqrt: {
>       const R s = std::sqrt(x);
>       if (!usable(s) ||
>           x < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
>         return {};
>       }
>       return around(s, std::fma(-s, s, x));  // x - s * s, exactly
>     }
>   }
>   return {};
> }
>
> // The exact ends of an operation on two ranges, from the ends of the operands.
> template <class R>
> Exact<R> exact_low(IntervalOp op, const B<R>& a, const B<R>& b) {
>   switch (op) {
>     case IntervalOp::Add:
>       return exact(op, a.lo, b.lo);
>     case IntervalOp::Sub:
>       return exact(op, a.lo, b.hi);
>     case IntervalOp::Sqrt:
>       return a.lo <= R(0) ? Exact<R>{R(0), R(0), true} : exact(op, a.lo, R(0));
>     default: {
>       Exact<R> least{std::numeric_limits<R>::infinity(), std::numeric_limits<R>::infinity(), true};
>       for (const R x : {a.lo, a.hi}) {
>         for (const R y : {b.lo, b.hi}) {
>           const Exact<R> e = exact(op, x, y);
>           if (!e.known) return {};
>           if (e.down < least.down || (e.down == least.down && e.up < least.up)) least = e;
>         }
>       }
>       return least;
>     }
>   }
> }
> template <class R>
> Exact<R> exact_high(IntervalOp op, const B<R>& a, const B<R>& b) {
>   switch (op) {
>     case IntervalOp::Add:
>       return exact(op, a.hi, b.hi);
>     case IntervalOp::Sub:
>       return exact(op, a.hi, b.lo);
>     case IntervalOp::Sqrt:
>       return a.hi == R(0) ? Exact<R>{R(0), R(0), true} : exact(op, a.hi, R(0));
>     default: {
>       Exact<R> most{-std::numeric_limits<R>::infinity(), -std::numeric_limits<R>::infinity(), true};
>       for (const R x : {a.lo, a.hi}) {
>         for (const R y : {b.lo, b.hi}) {
>           const Exact<R> e = exact(op, x, y);
>           if (!e.known) return {};
>           if (e.up > most.up || (e.up == most.up && e.down > most.down)) most = e;
>         }
>       }
>       return most;
>     }
>   }
> }
>
> template <class R>
> B<R> on_host(IntervalOp op, const B<R>& a, const B<R>& b) {
>   using M = fg::IntervalMath<R>;
>   switch (op) {
>     case IntervalOp::Add:
>       return M::add(a, b);
>     case IntervalOp::Sub:
>       return M::sub(a, b);
>     case IntervalOp::Mul:
>       return M::mul(a, b);
>     case IntervalOp::Div:
>       return M::div(a, b);
>     case IntervalOp::Sqrt:
>       return M::sqrt(a);
>   }
>   return M::invalid();
> }
>
> // Seeded operands: numbers of both signs over many sizes, ranges of one number and wider ones,
> // some across zero.
> template <class R>
> void operands(IntervalOp op, std::size_t count, std::vector<B<R>>& a, std::vector<B<R>>& b) {
>   std::mt19937_64 rng(0x5eed'0003ULL + static_cast<std::uint64_t>(op) * 16 + sizeof(R));
>   const int reach = sizeof(R) == 4 ? 20 : 40;
>   const auto number = [&] {
>     const double mantissa = 1.0 + static_cast<double>(rng() >> 11) * 0x1.0p-53;
>     const int exponent = static_cast<int>(rng() % static_cast<unsigned>(2 * reach + 1)) - reach;
>     const R v = static_cast<R>(std::ldexp(mantissa, exponent));
>     return (rng() & 1U) != 0 ? -v : v;
>   };
>   const auto range = [&] {
>     const R x = number();
>     if ((rng() & 3U) == 0) return B<R>{x, x};
>     const R y = (rng() & 1U) != 0 ? number() : x * (R(1) + std::numeric_limits<R>::epsilon() * 8);
>     return x < y ? B<R>{x, y} : B<R>{y, x};
>   };
>   a.resize(count);
>   b.resize(count);
>   for (std::size_t i = 0; i < count; ++i) {
>     a[i] = range();
>     b[i] = range();
>     if (op == IntervalOp::Sqrt && (rng() & 7U) != 0) {
>       a[i] = {std::fabs(a[i].lo) < std::fabs(a[i].hi) ? std::fabs(a[i].lo) : std::fabs(a[i].hi),
>               std::fabs(a[i].lo) < std::fabs(a[i].hi) ? std::fabs(a[i].hi) : std::fabs(a[i].lo)};
>     }
>   }
> }
>
> template <class R>
> bool zero_in(const B<R>& b) {
>   return !(b.lo > R(0) || b.hi < R(0));
> }
>
> const char* name_of(IntervalOp op) {
>   static const char* const kNames[] = {"add", "sub", "mul", "div", "sqrt"};
>   return kNames[static_cast<int>(op)];
> }
>
> constexpr std::size_t kPairs = 1'000'000;
> constexpr IntervalOp kOps[] = {IntervalOp::Add, IntervalOp::Sub, IntervalOp::Mul, IntervalOp::Div,
>                                IntervalOp::Sqrt};
>
> // Mark 71. The fallback: the range holds the exact result, and each end is the correctly rounded
> // one or the float next to it on the outside.
> template <class R>
> void fallback_is_right(const char* type) {
>   for (const IntervalOp op : kOps) {
>     std::vector<B<R>> a;
>     std::vector<B<R>> b;
>     operands(op, kPairs, a, b);
>     std::size_t checked = 0;
>     std::size_t open = 0;     // the exact result is outside the range
>     std::size_t loose = 0;    // an end is more than one float from the correctly rounded one
>     std::size_t whole = 0;    // a divisor across zero: the whole line
>     std::size_t nothing = 0;  // a root of numbers below zero: nothing
>     for (std::size_t i = 0; i < kPairs; ++i) {
>       const B<R> r = on_host(op, a[i], b[i]);
>       if (op == IntervalOp::Div && zero_in(b[i])) {
>         open += r.lo == -std::numeric_limits<R>::infinity() &&
>                         r.hi == std::numeric_limits<R>::infinity()
>                     ? 0
>                     : 1;
>         ++whole;
>         continue;
>       }
>       if (op == IntervalOp::Sqrt && a[i].hi < R(0)) {
>         open += std::isnan(r.lo) && std::isnan(r.hi) ? 0 : 1;
>         ++nothing;
>         continue;
>       }
>       const Exact<R> lo = exact_low(op, a[i], b[i]);
>       const Exact<R> hi = exact_high(op, a[i], b[i]);
>       if (!lo.known || !hi.known) continue;
>       ++checked;
>       open += r.lo <= lo.down && r.hi >= hi.up ? 0 : 1;
>       loose += r.lo >= below(lo.down) && r.hi <= above(hi.up) ? 0 : 1;
>     }
>     EXPECT_EQ(open, 0U) << type << " " << name_of(op);
>     EXPECT_EQ(loose, 0U) << type << " " << name_of(op);
>     EXPECT_GT(checked, kPairs * 7 / 10) << type << " " << name_of(op);
>     std::printf(
>         "[ measured ] %s %-4s on the processor: %zu ranges checked against the exact result, %zu "
>         "do not hold it, %zu have an end more than one float out (%zu the whole line, %zu "
>         "nothing)\n",
>         type, name_of(op), checked, open, loose, whole, nothing);
>   }
> }
>
> // Mark 72. The GPU, with CUDA's directed rounding: the range holds the exact result, each end is
> // the correctly rounded one, and the range lies inside the fallback's.
> template <class R>
> void gpu_is_right(const char* type) {
>   for (const IntervalOp op : kOps) {
>     std::vector<B<R>> a;
>     std::vector<B<R>> b;
>     operands(op, kPairs, a, b);
>     std::vector<B<R>> out(kPairs);
>     std::string why;
>     if (!fg::gpu::interval_probe(op, a, b, out, why)) {
>       GTEST_SKIP() << why;
>     }
>     std::size_t checked = 0;
>     std::size_t open = 0;
>     std::size_t not_tight = 0;  // an end is not the correctly rounded one
>     std::size_t outside = 0;    // not inside the fallback's range
>     for (std::size_t i = 0; i < kPairs; ++i) {
>       const B<R> r = out[i];
>       const B<R> host = on_host(op, a[i], b[i]);
>       if ((op == IntervalOp::Div && zero_in(b[i])) || (op == IntervalOp::Sqrt && a[i].hi < R(0))) {
>         const bool same = std::isnan(host.lo) ? std::isnan(r.lo) && std::isnan(r.hi)
>                                               : r.lo == host.lo && r.hi == host.hi;
>         if (!same && open == 0) {
>           std::printf(
>               "[ first ] %s: a [%g, %g] b [%g, %g] gives [%g, %g] on the GPU and [%g, %g] "
>               "on the processor\n",
>               name_of(op), double(a[i].lo), double(a[i].hi), double(b[i].lo), double(b[i].hi),
>               double(r.lo), double(r.hi), double(host.lo), double(host.hi));
>         }
>         open += same ? 0 : 1;
>         continue;
>       }
>       outside += r.lo >= host.lo && r.hi <= host.hi ? 0 : 1;
>       const Exact<R> lo = exact_low(op, a[i], b[i]);
>       const Exact<R> hi = exact_high(op, a[i], b[i]);
>       if (!lo.known || !hi.known) continue;
>       ++checked;
>       open += r.lo <= lo.down && r.hi >= hi.up ? 0 : 1;
>       not_tight += r.lo == lo.down && r.hi == hi.up ? 0 : 1;
>     }
>     EXPECT_EQ(open, 0U) << type << " " << name_of(op);
>     EXPECT_EQ(not_tight, 0U) << type << " " << name_of(op);
>     EXPECT_EQ(outside, 0U) << type << " " << name_of(op);
>     EXPECT_GT(checked, kPairs * 7 / 10) << type << " " << name_of(op);
>     std::printf(
>         "[ measured ] %s %-4s on the GPU: %zu ranges checked against the exact result, %zu do "
>         "not hold it, %zu have an end that is not the correctly rounded one, %zu reach outside "
>         "the processor's range\n",
>         type, name_of(op), checked, open, not_tight, outside);
>   }
> }
>
> }  // namespace
>
> TEST(IntervalMath, TheFallbackHoldsTheExactResultWithinOneFloatInFloat64) {
>   fallback_is_right<double>("float64");
> }
> TEST(IntervalMath, TheFallbackHoldsTheExactResultWithinOneFloatInFloat32) {
>   fallback_is_right<float>("float32");
> }
> TEST(IntervalMath, TheGpuRoundsEachEndCorrectlyInFloat64) { gpu_is_right<double>("float64"); }
> TEST(IntervalMath, TheGpuRoundsEachEndCorrectlyInFloat32) { gpu_is_right<float>("float32"); }
>
> // Special values, the same in both types: zero, infinity, the largest and the smallest numbers.
> template <class R>
> void special_values() {
>   using M = fg::IntervalMath<R>;
>   // Read through volatile, so that the compiler works none of this out before the program runs.
>   volatile R not_folded[3] = {std::numeric_limits<R>::infinity(), std::numeric_limits<R>::max(),
>                               std::numeric_limits<R>::denorm_min()};
>   const R inf = not_folded[0];
>   const R big = not_folded[1];
>   const R tiny = not_folded[2];
>   // Zero times infinity is zero, as for sets of real numbers.
>   B<R> r = M::mul({R(0), R(0)}, {R(1), inf});
>   EXPECT_TRUE(r.lo <= R(0) && r.lo >= -tiny);
>   EXPECT_TRUE(r.hi >= R(0) && r.hi <= tiny);
>   // Infinite ends stay infinite, and a finite end next to them is still rounded outward.
>   r = M::add({R(1), inf}, {R(1), R(2)});
>   EXPECT_LE(r.lo, R(2));
>   EXPECT_EQ(r.hi, inf);
>   // An overflow: the exact sum is above the largest float, which is therefore a lower end.
>   r = M::add({big, big}, {big, big});
>   EXPECT_EQ(r.lo, big);
>   EXPECT_EQ(r.hi, inf);
>   // The smallest number halved is not zero: the range still holds it.
>   r = M::mul({tiny, tiny}, {R(0.5), R(0.5)});
>   EXPECT_LE(r.lo, R(0));
>   EXPECT_GE(r.hi, tiny);
>   // A divisor that holds zero gives the whole line, a root of numbers below zero nothing.
>   r = M::div({R(1), R(2)}, {R(-1), R(1)});
>   EXPECT_EQ(r.lo, -inf);
>   EXPECT_EQ(r.hi, inf);
>   r = M::div({R(1), R(2)}, {R(0), R(0)});
>   EXPECT_EQ(r.lo, -inf);
>   EXPECT_EQ(r.hi, inf);
>   r = M::sqrt({R(-2), R(-1)});
>   EXPECT_TRUE(std::isnan(r.lo) && std::isnan(r.hi));
>   // The root of a range across zero is the root of its part from zero up.
>   r = M::sqrt({R(-1), R(4)});
>   EXPECT_EQ(r.lo, R(0));
>   EXPECT_GE(r.hi, R(2));
>   EXPECT_LE(r.hi, above(R(2)));
>   r = M::sqrt({R(0), R(0)});
>   EXPECT_EQ(r.lo, R(0));
>   EXPECT_EQ(r.hi, R(0));
>   // What holds nothing gives what holds nothing.
>   r = M::add(M::invalid(), {R(1), R(2)});
>   EXPECT_FALSE(M::is_valid(r));
>   r = M::div(M::invalid(), {R(-1), R(1)});
>   EXPECT_FALSE(M::is_valid(r));
> }
> TEST(IntervalMath, SpecialValues) {
>   special_values<double>();
>   special_values<float>();
> }
>
> // The interval type of the engine goes through the same place and gives what it gave before.
> TEST(IntervalMath, TheEnginesIntervalIsTheFallbackInFloat64) {
>   std::vector<B<double>> a;
>   std::vector<B<double>> b;
>   operands(IntervalOp::Mul, 100'000, a, b);
>   for (std::size_t i = 0; i < a.size(); ++i) {
>     const fg::Interval x(a[i].lo, a[i].hi);
>     const fg::Interval y(b[i].lo, b[i].hi);
>     const auto same = [](const fg::Interval& got, const B<double>& want) {
>       return (got.lo() == want.lo && got.hi() == want.hi) ||
>              (std::isnan(got.lo()) && std::isnan(want.lo));
>     };
>     using M = fg::IntervalMath<double>;
>     ASSERT_TRUE(same(x + y, M::add(a[i], b[i])));
>     ASSERT_TRUE(same(x - y, M::sub(a[i], b[i])));
>     ASSERT_TRUE(same(x * y, M::mul(a[i], b[i])));
>     ASSERT_TRUE(same(x / y, M::div(a[i], b[i])));
>     ASSERT_TRUE(same(fg::sqrt(x), M::sqrt(a[i])));
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[B_15]] - `contains` [EXTRACTED]
- [[Exact]] - `contains` [EXTRACTED]
- [[TEST()_53]] - `contains` [EXTRACTED]
- [[above()_1]] - `contains` [EXTRACTED]
- [[around()_1]] - `contains` [EXTRACTED]
- [[below()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[exact()]] - `contains` [EXTRACTED]
- [[exact_high()]] - `contains` [EXTRACTED]
- [[exact_low()]] - `contains` [EXTRACTED]
- [[fallback_is_right()]] - `contains` [EXTRACTED]
- [[gpu_is_right()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[interval_math.h]] - `imports` [EXTRACTED]
- [[interval_probe.h]] - `imports` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[name_of()]] - `contains` [EXTRACTED]
- [[on_host()]] - `contains` [EXTRACTED]
- [[operands()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[special_values()]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[usable()_2]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[zero_in()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95