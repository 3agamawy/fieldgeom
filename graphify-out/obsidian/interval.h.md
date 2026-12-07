---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# interval.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/interval.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h) · 192 lines

Recent commits:

- 2026-12-05 · `ab9c5065` · core: interval operations that are exact by nature add no width
- 2026-12-05 · `e33642bb` · core: Interval with outward rounding (P2 criterion 1)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Interval arithmetic in float64 with outward rounding. Every bound in the engine rests on this.
//
// A result always contains the exact result of the operation on every pair of points of its
// operands. Each computed bound is stepped to the next representable number (std::nextafter):
// add, subtract, multiply, divide and square root are correctly rounded by IEEE 754, so one step
// is enough. The rounding mode is never changed, so there is no hidden global state. This needs a
// build without fast-math and without fused multiply-add contraction, which a unit test checks.
//
// Negation, abs, min, max and hull are exact. An interval is never compared with `<`: use
// certainly_less and possibly_less, which say which of the three cases holds.
```

> [!abstract]- Full source (192 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Interval arithmetic in float64 with outward rounding. Every bound in the engine rests on this.
> //
> // A result always contains the exact result of the operation on every pair of points of its
> // operands. Each computed bound is stepped to the next representable number (std::nextafter):
> // add, subtract, multiply, divide and square root are correctly rounded by IEEE 754, so one step
> // is enough. The rounding mode is never changed, so there is no hidden global state. This needs a
> // build without fast-math and without fused multiply-add contraction, which a unit test checks.
> //
> // Negation, abs, min, max and hull are exact. An interval is never compared with `<`: use
> // certainly_less and possibly_less, which say which of the three cases holds.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
>
> namespace fg {
>
> class Interval {
>  public:
>   constexpr Interval() = default;
>   // A point. Implicit, so that kernels written once for double and Interval can mix constants in.
>   constexpr Interval(double x) : lo_(x), hi_(x) {}  // NOLINT(google-explicit-constructor)
>   // Requires lo <= hi.
>   constexpr Interval(double lo, double hi) : lo_(lo), hi_(hi) {}
>
>   static constexpr Interval entire() {
>     return {-std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()};
>   }
>   // What an operation outside its domain returns. Nothing is contained in it.
>   static constexpr Interval invalid() {
>     return {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
>   }
>
>   constexpr double lo() const { return lo_; }
>   constexpr double hi() const { return hi_; }
>   constexpr bool is_valid() const { return lo_ <= hi_; }
>   constexpr bool contains(double x) const { return lo_ <= x && x <= hi_; }
>   constexpr bool contains(const Interval& o) const { return lo_ <= o.lo_ && o.hi_ <= hi_; }
>
>   // A point of the interval near its middle. Finite for a bounded interval.
>   double mid() const { return std::clamp(0.5 * lo_ + 0.5 * hi_, lo_, hi_); }
>   // A radius r with [mid - r, mid + r] containing the interval.
>   double rad() const {
>     const double m = mid();
>     return std::nextafter(std::max(m - lo_, hi_ - m), std::numeric_limits<double>::infinity());
>   }
>
>   friend constexpr bool operator==(const Interval&, const Interval&) = default;
>
>  private:
>   double lo_ = 0.0;
>   double hi_ = 0.0;
> };
>
> namespace detail {
> inline double down(double x) { return std::nextafter(x, -std::numeric_limits<double>::infinity()); }
> inline double up(double x) { return std::nextafter(x, std::numeric_limits<double>::infinity()); }
> // A product in which zero times infinity is zero, as it is for sets of real numbers.
> inline double product(double x, double y) { return (x == 0.0 || y == 0.0) ? 0.0 : x * y; }
> // Is the interval exactly this one number?
> constexpr bool is(const Interval& a, double x) { return a.lo() == x && a.hi() == x; }
> }  // namespace detail
>
> constexpr Interval operator-(const Interval& a) { return {-a.hi(), -a.lo()}; }
>
> // Adding exactly 0 and multiplying by exactly 0, 1 or -1 have exact results, so nothing is
> // stepped outward there. That keeps a transform whose matrix is the identity, or a turn by a
> // right angle, exact instead of a rounding step wide per entry.
> inline Interval operator+(const Interval& a, const Interval& b) {
>   if (detail::is(a, 0.0)) {
>     return b;
>   }
>   if (detail::is(b, 0.0)) {
>     return a;
>   }
>   return {detail::down(a.lo() + b.lo()), detail::up(a.hi() + b.hi())};
> }
> inline Interval operator-(const Interval& a, const Interval& b) {
>   if (detail::is(a, 0.0)) {
>     return -b;
>   }
>   if (detail::is(b, 0.0)) {
>     return a;
>   }
>   return {detail::down(a.lo() - b.hi()), detail::up(a.hi() - b.lo())};
> }
> inline Interval operator*(const Interval& a, const Interval& b) {
>   if (a.lo() == a.hi() && a.is_valid() && b.is_valid()) {
>     if (a.lo() == 0.0) {
>       return Interval(0.0);
>     }
>     if (a.lo() == 1.0) {
>       return b;
>     }
>     if (a.lo() == -1.0) {
>       return -b;
>     }
>   }
>   if (b.lo() == b.hi() && a.is_valid() && b.is_valid()) {
>     if (b.lo() == 0.0) {
>       return Interval(0.0);
>     }
>     if (b.lo() == 1.0) {
>       return a;
>     }
>     if (b.lo() == -1.0) {
>       return -a;
>     }
>   }
>   const double p1 = detail::product(a.lo(), b.lo());
>   const double p2 = detail::product(a.lo(), b.hi());
>   const double p3 = detail::product(a.hi(), b.lo());
>   const double p4 = detail::product(a.hi(), b.hi());
>   return {detail::down(std::min(std::min(p1, p2), std::min(p3, p4))),
>           detail::up(std::max(std::max(p1, p2), std::max(p3, p4)))};
> }
> // A divisor that contains zero gives the whole line.
> inline Interval operator/(const Interval& a, const Interval& b) {
>   if (!(b.lo() > 0.0 || b.hi() < 0.0)) {
>     return (a.is_valid() && b.is_valid()) ? Interval::entire() : Interval::invalid();
>   }
>   const double q1 = a.lo() / b.lo();
>   const double q2 = a.lo() / b.hi();
>   const double q3 = a.hi() / b.lo();
>   const double q4 = a.hi() / b.hi();
>   return {detail::down(std::min(std::min(q1, q2), std::min(q3, q4))),
>           detail::up(std::max(std::max(q1, q2), std::max(q3, q4)))};
> }
> inline Interval& operator+=(Interval& a, const Interval& b) { return a = a + b; }
> inline Interval& operator-=(Interval& a, const Interval& b) { return a = a - b; }
> inline Interval& operator*=(Interval& a, const Interval& b) { return a = a * b; }
> inline Interval& operator/=(Interval& a, const Interval& b) { return a = a / b; }
>
> // The square. Unlike a * a it knows both factors are the same number, so it is never negative.
> inline Interval sqr(const Interval& a) {
>   if (detail::is(a, 0.0)) {
>     return a;
>   }
>   const double l = a.lo() * a.lo();
>   const double h = a.hi() * a.hi();
>   if (a.lo() >= 0.0) {
>     return {std::max(0.0, detail::down(l)), detail::up(h)};
>   }
>   if (a.hi() <= 0.0) {
>     return {std::max(0.0, detail::down(h)), detail::up(l)};
>   }
>   return {0.0, detail::up(std::max(l, h))};
> }
> // The square root of the part of the interval that is not negative. Invalid if there is none.
> inline Interval sqrt(const Interval& a) {
>   if (!(a.hi() >= 0.0)) {
>     return Interval::invalid();
>   }
>   const double lo = a.lo() <= 0.0 ? 0.0 : std::max(0.0, detail::down(std::sqrt(a.lo())));
>   return {lo, a.hi() == 0.0 ? 0.0 : detail::up(std::sqrt(a.hi()))};
> }
> constexpr Interval abs(const Interval& a) {
>   if (a.lo() >= 0.0) {
>     return a;
>   }
>   if (a.hi() <= 0.0) {
>     return -a;
>   }
>   return {0.0, std::max(-a.lo(), a.hi())};
> }
> constexpr Interval min(const Interval& a, const Interval& b) {
>   return {std::min(a.lo(), b.lo()), std::min(a.hi(), b.hi())};
> }
> constexpr Interval max(const Interval& a, const Interval& b) {
>   return {std::max(a.lo(), b.lo()), std::max(a.hi(), b.hi())};
> }
> // The smallest interval that contains both.
> constexpr Interval hull(const Interval& a, const Interval& b) {
>   return {std::min(a.lo(), b.lo()), std::max(a.hi(), b.hi())};
> }
>
> // True when every point of a is less than every point of b.
> constexpr bool certainly_less(const Interval& a, const Interval& b) { return a.hi() < b.lo(); }
> // True when some point of a is less than some point of b.
> constexpr bool possibly_less(const Interval& a, const Interval& b) { return a.lo() < b.hi(); }
>
> // The same names for double, so that a kernel template compiles for both scalar types.
> constexpr double sqr(double x) { return x * x; }
> inline double sqrt(double x) { return std::sqrt(x); }
> inline double abs(double x) { return std::fabs(x); }
> constexpr double min(double a, double b) { return a < b ? a : b; }
> constexpr double max(double a, double b) { return a < b ? b : a; }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Interval]] - `contains` [EXTRACTED]
- [[abs()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[certainly_less()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[down()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[hull()]] - `contains` [EXTRACTED]
- [[interval_test.cpp]] - `imports` [EXTRACTED]
- [[is()]] - `contains` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[kernels.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[max()]] - `contains` [EXTRACTED]
- [[min()]] - `contains` [EXTRACTED]
- [[operator-()]] - `contains` [EXTRACTED]
- [[possibly_less()]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[product()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[sqr()]] - `contains` [EXTRACTED]
- [[sqrt()]] - `contains` [EXTRACTED]
- [[up()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan