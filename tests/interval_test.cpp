// Tests for fg::Interval (P2 criterion 1): every operation encloses the exact result, checked
// against error-free transformations, plus the floating-point environment the enclosures rely on.
#include <gtest/gtest.h>

#include <cfenv>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <random>

#include "fieldgeom/core/interval.h"

namespace {

using fg::Interval;

constexpr double kInf = std::numeric_limits<double>::infinity();
constexpr std::uint64_t kSeed = 0x5eed'2a01;
constexpr int kPairs = 200'000;

double unit(std::mt19937_64& rng) {
  // 53 random bits: the same sequence on every compiler, unlike the standard distributions.
  return static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
}

// A value with a random sign and a magnitude between 2^-30 and 2^30, now and then exactly zero.
double random_value(std::mt19937_64& rng) {
  if (rng() % 64 == 0) {
    return 0.0;
  }
  const double mag = std::ldexp(1.0 + unit(rng), static_cast<int>(rng() % 61) - 30);
  return (rng() & 1) != 0 ? mag : -mag;
}

Interval random_interval(std::mt19937_64& rng) {
  const double a = random_value(rng);
  if (rng() % 8 == 0) {
    return Interval(a);
  }
  // Mostly narrow intervals, as in use, and some wide ones that straddle zero.
  const double b = rng() % 4 == 0 ? random_value(rng) : a + std::ldexp(random_value(rng), -20);
  return Interval(std::fmin(a, b), std::fmax(a, b));
}

double pick(std::mt19937_64& rng, const Interval& a) {
  switch (rng() % 4) {
    case 0:
      return a.lo();
    case 1:
      return a.hi();
    default: {
      const double x = a.lo() + (a.hi() - a.lo()) * unit(rng);
      return std::fmin(std::fmax(x, a.lo()), a.hi());
    }
  }
}

// The exact value is `rounded + err`, where only the sign of `err` is needed and its size is at
// most half a unit in the last place of `rounded`.
struct Exact {
  double rounded;
  int err_sign;
};

int sign(double x) { return (x > 0.0) - (x < 0.0); }

Exact exact_sum(double x, double y) {
  const double s = x + y;
  const double bb = s - x;
  const double e = (x - (s - bb)) + (y - bb);  // Knuth's two-sum: s + e is the exact sum
  return {s, sign(e)};
}
Exact exact_product(double x, double y) {
  const double p = x * y;
  return {p, sign(std::fma(x, y, -p))};  // the function fma is exact by definition
}
Exact exact_quotient(double x, double y) {
  const double q = x / y;
  return {q, sign(std::fma(-q, y, x)) * sign(y)};  // x / y - q = (x - q y) / y
}
Exact exact_sqrt(double x) {
  const double s = std::sqrt(x);
  return {s, sign(std::fma(-s, s, x))};  // sqrt(x) - s has the sign of x - s^2
}

bool encloses(const Interval& r, const Exact& v) {
  const bool above_lo = v.rounded > r.lo() || (v.rounded == r.lo() && v.err_sign >= 0);
  const bool below_hi = v.rounded < r.hi() || (v.rounded == r.hi() && v.err_sign <= 0);
  return above_lo && below_hi;
}

// One step either side of the rounded result, or the result itself where the operation is exact
// by its nature (adding 0, multiplying by 0, 1 or -1).
bool one_step_wide(const Interval& r, double rounded) {
  return (r.lo() == std::nextafter(rounded, -kInf) && r.hi() == std::nextafter(rounded, kInf)) ||
         (r.lo() == rounded && r.hi() == rounded);
}

TEST(FloatingPoint, RoundsToNearestWithoutContractionOrReassociation) {
  EXPECT_EQ(std::fegetround(), FE_TONEAREST);
  // (1 + 2^-27)(1 - 2^-27) = 1 - 2^-54 rounds to 1. A fused multiply-add would keep the -2^-54.
  volatile double a = 1.0 + std::ldexp(1.0, -27);
  volatile double b = 1.0 - std::ldexp(1.0, -27);
  volatile double one = 1.0;
  const double contracted = a * b - one;
  EXPECT_EQ(contracted, 0.0) << "the compiler fused a multiply and an add";
  // (big + 1) - big is 0 in float64. Fast-math would reorder it to 1.
  volatile double big = 1e16;
  const double reordered = (big + one) - big;
  EXPECT_EQ(reordered, 0.0) << "the compiler reordered a sum";
  volatile double zero = 0.0;
  const double nan = zero / zero;
  EXPECT_TRUE(nan != nan) << "the compiler assumes there are no NaNs";
}

TEST(Interval, PointOperationsEncloseTheExactResultWithinOneStep) {
  std::mt19937_64 rng(kSeed);
  int failures = 0;
  for (int i = 0; i < kPairs; ++i) {
    const double x = random_value(rng);
    const double y = random_value(rng);
    const Interval ix(x);
    const Interval iy(y);
    failures += !encloses(ix + iy, exact_sum(x, y)) || !one_step_wide(ix + iy, x + y);
    failures += !encloses(ix - iy, exact_sum(x, -y)) || !one_step_wide(ix - iy, x - y);
    failures += !encloses(ix * iy, exact_product(x, y)) || !one_step_wide(ix * iy, x * y);
    failures += !encloses(sqr(ix), exact_product(x, x));
    if (y != 0.0) {
      failures += !encloses(ix / iy, exact_quotient(x, y)) || !one_step_wide(ix / iy, x / y);
    }
    const double ax = std::fabs(x);
    failures += !encloses(sqrt(Interval(ax)), exact_sqrt(ax));
  }
  EXPECT_EQ(failures, 0) << "seed " << kSeed;
}

TEST(Interval, OperationsOnIntervalsEncloseEveryPointResult) {
  std::mt19937_64 rng(kSeed + 1);
  int failures = 0;
  for (int i = 0; i < kPairs; ++i) {
    const Interval a = random_interval(rng);
    const Interval b = random_interval(rng);
    const Interval sum = a + b;
    const Interval diff = a - b;
    const Interval prod = a * b;
    const Interval quot = a / b;
    const Interval square = sqr(a);
    const Interval root = sqrt(abs(a));
    for (int k = 0; k < 4; ++k) {
      const double x = pick(rng, a);
      const double y = pick(rng, b);
      failures += !encloses(sum, exact_sum(x, y));
      failures += !encloses(diff, exact_sum(x, -y));
      failures += !encloses(prod, exact_product(x, y));
      failures += !encloses(square, exact_product(x, x));
      failures += !encloses(root, exact_sqrt(std::fabs(x)));
      if (y != 0.0) {
        failures += !encloses(quot, exact_quotient(x, y));
      }
      failures += !abs(a).contains(std::fabs(x));
      failures += !min(a, b).contains(std::fmin(x, y));
      failures += !max(a, b).contains(std::fmax(x, y));
      failures += !(-a).contains(-x);
      failures += !hull(a, b).contains(x) || !hull(a, b).contains(y);
    }
    failures += !a.contains(a.mid());
    failures += !(a.mid() - a.rad() <= a.lo() && a.mid() + a.rad() >= a.hi());
  }
  EXPECT_EQ(failures, 0) << "seed " << kSeed + 1;
}

TEST(Interval, AWiderInputNeverGivesANarrowerResult) {
  std::mt19937_64 rng(kSeed + 2);
  int failures = 0;
  for (int i = 0; i < kPairs / 4; ++i) {
    const Interval a = random_interval(rng);
    const Interval b = random_interval(rng);
    const Interval a2 = hull(a, random_interval(rng));
    const Interval b2 = hull(b, random_interval(rng));
    failures += !(a2 + b2).contains(a + b);
    failures += !(a2 - b2).contains(a - b);
    failures += !(a2 * b2).contains(a * b);
    failures += !(a2 / b2).contains(a / b);
    failures += !sqr(a2).contains(sqr(a));
    failures += !sqrt(abs(a2)).contains(sqrt(abs(a)));
  }
  EXPECT_EQ(failures, 0) << "seed " << kSeed + 2;
}

TEST(Interval, MinMaxAbsNegationAndHullAreExact) {
  const Interval a(-3.0, 2.0);
  const Interval b(1.0, 5.0);
  EXPECT_EQ(min(a, b), Interval(-3.0, 2.0));
  EXPECT_EQ(max(a, b), Interval(1.0, 5.0));
  EXPECT_EQ(abs(a), Interval(0.0, 3.0));
  EXPECT_EQ(abs(Interval(-5.0, -1.0)), Interval(1.0, 5.0));
  EXPECT_EQ(-a, Interval(-2.0, 3.0));
  EXPECT_EQ(hull(a, b), Interval(-3.0, 5.0));
  EXPECT_EQ(Interval(4.0).lo(), 4.0);
  EXPECT_EQ(Interval(4.0).hi(), 4.0);
}

TEST(Interval, OperationsThatAreExactByNatureAddNoWidth) {
  const Interval a(0.1, 0.3);
  EXPECT_EQ(a + Interval(0.0), a);
  EXPECT_EQ(Interval(0.0) + a, a);
  EXPECT_EQ(a - Interval(0.0), a);
  EXPECT_EQ(Interval(0.0) - a, -a);
  EXPECT_EQ(a * Interval(1.0), a);
  EXPECT_EQ(Interval(1.0) * a, a);
  EXPECT_EQ(a * Interval(-1.0), -a);
  EXPECT_EQ(Interval(-1.0) * a, -a);
  EXPECT_EQ(a * Interval(0.0), Interval(0.0));
  EXPECT_EQ(Interval(0.0) * a, Interval(0.0));
  EXPECT_EQ(sqr(Interval(0.0)), Interval(0.0));
  EXPECT_EQ(sqrt(Interval(0.0)), Interval(0.0));
  // Anything else is still stepped outward, even when the float64 result happens to be exact.
  EXPECT_EQ(Interval(2.0) * Interval(3.0),
            Interval(std::nextafter(6.0, 0.0), std::nextafter(6.0, 7.0)));
}

TEST(Interval, ZeroAndInfinity) {
  EXPECT_EQ(Interval(1.0, 2.0) / Interval(-1.0, 1.0), Interval::entire());
  EXPECT_EQ(Interval(1.0, 2.0) / Interval(0.0), Interval::entire());
  // Zero times anything is zero, also when the other factor is unbounded.
  const Interval z = Interval(0.0) * Interval::entire();
  EXPECT_TRUE(z.is_valid());
  EXPECT_TRUE(z.contains(0.0));
  EXPECT_LE(z.hi() - z.lo(), 1e-300);
  // The square of an interval across zero starts at exactly zero, and so does its root.
  EXPECT_EQ(sqr(Interval(-2.0, 3.0)).lo(), 0.0);
  EXPECT_GE(sqr(Interval(-2.0, 3.0)).hi(), 9.0);
  EXPECT_EQ(sqrt(Interval(-1.0, 4.0)).lo(), 0.0);
  EXPECT_GE(sqrt(Interval(-1.0, 4.0)).hi(), 2.0);
  EXPECT_EQ(sqrt(Interval(0.0)).lo(), 0.0);
  EXPECT_FALSE(sqrt(Interval(-2.0, -1.0)).is_valid());
  // Overflow widens to infinity and never wraps.
  const double huge = std::numeric_limits<double>::max();
  EXPECT_EQ((Interval(huge) + Interval(huge)).hi(), kInf);
  EXPECT_GE((Interval(huge) + Interval(huge)).lo(), huge);
  EXPECT_TRUE(Interval::entire().contains(Interval(-huge, huge)));
  EXPECT_FALSE(Interval::invalid().is_valid());
  EXPECT_FALSE(Interval::invalid().contains(0.0));
}

TEST(Interval, ComparisonsAreThreeValued) {
  const Interval a(1.0, 2.0);
  const Interval b(3.0, 4.0);
  const Interval c(1.5, 3.5);
  EXPECT_TRUE(certainly_less(a, b));
  EXPECT_FALSE(certainly_less(b, a));
  EXPECT_FALSE(certainly_less(a, c));
  EXPECT_FALSE(certainly_less(c, a));
  EXPECT_TRUE(possibly_less(a, c));
  EXPECT_TRUE(possibly_less(c, a));
  EXPECT_FALSE(possibly_less(b, a));
  EXPECT_FALSE(certainly_less(a, a));
}

// The step outward is the number std::nextafter gives, for every input: numbers of every size,
// the zeros, the smallest and the largest numbers, the infinities.
template <class R, class U>
std::uint64_t steps_that_differ(std::uint64_t tries) {
  using Math = fg::IntervalMath<R>;
  const R inf = std::numeric_limits<R>::infinity();
  const auto same = [](R a, R b) {
    if (a != a || b != b) return (a != a) && (b != b);
    U x = 0;
    U y = 0;
    std::memcpy(&x, &a, sizeof(R));
    std::memcpy(&y, &b, sizeof(R));
    return x == y;
  };
  std::uint64_t differ = 0;
  const auto check = [&](R x) {
    differ += same(Math::down(x), std::nextafter(x, -inf)) ? 0 : 1;
    differ += same(Math::up(x), std::nextafter(x, inf)) ? 0 : 1;
  };
  const R least = std::numeric_limits<R>::denorm_min();
  const R small = std::numeric_limits<R>::min();
  const R most = std::numeric_limits<R>::max();
  for (const R x : {R(0), -R(0), least, -least, small, -small, std::nextafter(small, R(0)),
                    -std::nextafter(small, R(0)), most, -most, inf, -inf, R(1), R(-1), R(2), R(-2),
                    std::nextafter(R(2), R(0)), std::numeric_limits<R>::quiet_NaN()}) {
    check(x);
  }
  std::mt19937_64 rng(kSeed + sizeof(R));
  for (std::uint64_t i = 0; i < tries; ++i) {
    const U bits = static_cast<U>(rng());  // any number there is, of any size
    R x = 0;
    std::memcpy(&x, &bits, sizeof(R));
    check(x);
  }
  return differ;
}
TEST(Interval, AStepOutwardIsTheNumberNextafterGives) {
  EXPECT_EQ((steps_that_differ<double, std::uint64_t>(2'000'000)), 0U);
  EXPECT_EQ((steps_that_differ<float, std::uint32_t>(2'000'000)), 0U);
}

}  // namespace
