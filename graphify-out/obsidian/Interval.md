---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 4"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# Interval

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval` · in [[interval.h]] · [include/fieldgeom/core/interval.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:23)

```cpp
class Interval {
 public:
  constexpr Interval() = default;
  // A point. Implicit, so that kernels written once for double and Interval can mix constants in.
  constexpr Interval(double x) : lo_(x), hi_(x) {}  // NOLINT(google-explicit-constructor)
  // Requires lo <= hi.
  constexpr Interval(double lo, double hi) : lo_(lo), hi_(hi) {}

  static constexpr Interval entire() {
    return {-std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()};
  }
  // What an operation outside its domain returns. Nothing is contained in it.
  static constexpr Interval invalid() {
    return {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
  }

  constexpr double lo() const { return lo_; }
  constexpr double hi() const { return hi_; }
  constexpr bool is_valid() const { return lo_ <= hi_; }
  constexpr bool contains(double x) const { return lo_ <= x && x <= hi_; }
  constexpr bool contains(const Interval& o) const { return lo_ <= o.lo_ && o.hi_ <= hi_; }

  // A point of the interval near its middle. Finite for a bounded interval.
  double mid() const { return std::clamp(0.5 * lo_ + 0.5 * hi_, lo_, hi_); }
  // A radius r with [mid - r, mid + r] containing the interval.
  double rad() const {
    const double m = mid();
    return IntervalMath<double>::up(std::max(m - lo_, hi_ - m));
  }

  friend constexpr bool operator==(const Interval&, const Interval&) = default;

 private:
  double lo_ = 0.0;
  double hi_ = 0.0;
};
```
<!-- context:end -->

## Connections
- [[dot-IVec3()]] - `references` [EXTRACTED]
- [[dot-Interval()]] - `method` [EXTRACTED]
- [[dot-add()_5]] - `references` [EXTRACTED]
- [[dot-contains()_2]] - `method` [EXTRACTED]
- [[dot-entire()]] - `method` [EXTRACTED]
- [[dot-hi()]] - `method` [EXTRACTED]
- [[dot-invalid()]] - `method` [EXTRACTED]
- [[dot-is_valid()_1]] - `method` [EXTRACTED]
- [[dot-lo()]] - `method` [EXTRACTED]
- [[dot-mid()_1]] - `method` [EXTRACTED]
- [[dot-of()_2]] - `references` [EXTRACTED]
- [[dot-offer()]] - `references` [EXTRACTED]
- [[dot-one_root()]] - `references` [EXTRACTED]
- [[dot-rad()]] - `method` [EXTRACTED]
- [[dot-range()_9]] - `references` [EXTRACTED]
- [[dot-solve()]] - `references` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Detail]] - `references` [EXTRACTED]
- [[Ends_1]] - `references` [EXTRACTED]
- [[Ends]] - `references` [EXTRACTED]
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Foot]] - `references` [EXTRACTED]
- [[Highest]] - `references` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Instr]] - `references` [EXTRACTED]
- [[LeafRange]] - `references` [EXTRACTED]
- [[LeafSample]] - `references` [EXTRACTED]
- [[Least]] - `references` [EXTRACTED]
- [[Link]] - `references` [EXTRACTED]
- [[Nearest]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[Placement]] - `references` [EXTRACTED]
- [[Plain_1]] - `references` [EXTRACTED]
- [[Root]] - `references` [EXTRACTED]
- [[Sample]] - `references` [EXTRACTED]
- [[Sample_3]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Slot_2]] - `references` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[SweptRange]] - `references` [EXTRACTED]
- [[SweptSample]] - `references` [EXTRACTED]
- [[TEST()_39]] - `references` [EXTRACTED]
- [[above()]] - `references` [EXTRACTED]
- [[abs()]] - `references` [EXTRACTED]
- [[add_conic()]] - `references` [EXTRACTED]
- [[aim()]] - `references` [EXTRACTED]
- [[along_move()]] - `references` [EXTRACTED]
- [[certainly_less()]] - `references` [EXTRACTED]
- [[clamp()]] - `references` [EXTRACTED]
- [[difference()]] - `references` [EXTRACTED]
- [[divide()]] - `references` [EXTRACTED]
- [[dot()_1]] - `references` [EXTRACTED]
- [[encloses()]] - `references` [EXTRACTED]
- [[ends()]] - `references` [EXTRACTED]
- [[feed()]] - `references` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[finite()_2]] - `references` [EXTRACTED]
- [[from()]] - `references` [EXTRACTED]
- [[half_width()_1]] - `references` [EXTRACTED]
- [[half_width()]] - `references` [EXTRACTED]
- [[horner()]] - `references` [EXTRACTED]
- [[horner_slope()]] - `references` [EXTRACTED]
- [[hull()_1]] - `references` [EXTRACTED]
- [[hull_of()]] - `references` [EXTRACTED]
- [[intersect()_1]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[is()_1]] - `references` [EXTRACTED]
- [[isolate()]] - `references` [EXTRACTED]
- [[least()_3]] - `references` [EXTRACTED]
- [[level()]] - `references` [EXTRACTED]
- [[magnitude()]] - `references` [EXTRACTED]
- [[max()]] - `references` [EXTRACTED]
- [[min()]] - `references` [EXTRACTED]
- [[multiply()]] - `references` [EXTRACTED]
- [[norm()_1]] - `references` [EXTRACTED]
- [[off_identity()]] - `references` [EXTRACTED]
- [[offer_cap()]] - `references` [EXTRACTED]
- [[offset_of()]] - `references` [EXTRACTED]
- [[on_stretch()]] - `references` [EXTRACTED]
- [[one_step_wide()]] - `references` [EXTRACTED]
- [[operator+()_1]] - `references` [EXTRACTED]
- [[operator-()_1]] - `references` [EXTRACTED]
- [[pick()]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[point_at()_4]] - `references` [EXTRACTED]
- [[positive()]] - `references` [EXTRACTED]
- [[possibly_less()]] - `references` [EXTRACTED]
- [[quadratic()_1]] - `references` [EXTRACTED]
- [[random_interval()]] - `references` [EXTRACTED]
- [[range()]] - `references` [EXTRACTED]
- [[ray_hits()]] - `references` [EXTRACTED]
- [[rho_of()]] - `references` [EXTRACTED]
- [[roots()]] - `references` [EXTRACTED]
- [[same()_4]] - `references` [EXTRACTED]
- [[sign_of()_1]] - `references` [EXTRACTED]
- [[sign_of()]] - `references` [EXTRACTED]
- [[split()]] - `references` [EXTRACTED]
- [[sqr()]] - `references` [EXTRACTED]
- [[sqr_norm()]] - `references` [EXTRACTED]
- [[sqrt()]] - `references` [EXTRACTED]
- [[stage_distance()]] - `references` [EXTRACTED]
- [[stationary()]] - `references` [EXTRACTED]
- [[stretch_of()]] - `references` [EXTRACTED]
- [[value()_1]] - `references` [EXTRACTED]
- [[width()]] - `references` [EXTRACTED]
- [[with_sign_of()]] - `references` [EXTRACTED]
- [[zero()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4