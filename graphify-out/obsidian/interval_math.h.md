---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# interval_math.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/interval_math.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h) · 185 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Outward rounding, in one place (docs/specs/STEPS_1_TO_7.md, step #3).
//
// add, sub, mul, div and sqrt of ranges of numbers. Each returns a range [lo, hi] that contains
// the exact result for every choice of numbers from its operands. There are two ways of rounding,
// with one meaning:
//
//   on the GPU   CUDA's directed-rounding functions (__fadd_rd, __dmul_ru, ...). Each end is the
//                correctly rounded one: no float lies between it and the exact result
//   elsewhere    the operation rounds to nearest, and each end is then stepped one unit in the
//                last place outward (nextafter). IEEE 754 rounds these five operations
//                correctly, so one step is enough. An end is at most one unit farther out than
//                the GPU's
//
// The rounding mode is never changed, so there is no hidden global state, and a result does not
// depend on what ran before. This needs a build without fast-math and without fused multiply-add
// contraction (tests/interval_test.cpp checks both).
//
// Zero times infinity is zero here, as it is for sets of real numbers. A divisor that contains
// zero gives the whole line. An operation outside its domain gives [NaN, NaN], which contains
// nothing.
//
// This is the only file of the engine that calls a directed-rounding function or steps a float
// outward: tools/check_layering.cmake refuses another.
```

> [!abstract]- Full source (185 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Outward rounding, in one place (docs/specs/STEPS_1_TO_7.md, step #3).
> //
> // add, sub, mul, div and sqrt of ranges of numbers. Each returns a range [lo, hi] that contains
> // the exact result for every choice of numbers from its operands. There are two ways of rounding,
> // with one meaning:
> //
> //   on the GPU   CUDA's directed-rounding functions (__fadd_rd, __dmul_ru, ...). Each end is the
> //                correctly rounded one: no float lies between it and the exact result
> //   elsewhere    the operation rounds to nearest, and each end is then stepped one unit in the
> //                last place outward (nextafter). IEEE 754 rounds these five operations
> //                correctly, so one step is enough. An end is at most one unit farther out than
> //                the GPU's
> //
> // The rounding mode is never changed, so there is no hidden global state, and a result does not
> // depend on what ran before. This needs a build without fast-math and without fused multiply-add
> // contraction (tests/interval_test.cpp checks both).
> //
> // Zero times infinity is zero here, as it is for sets of real numbers. A divisor that contains
> // zero gives the whole line. An operation outside its domain gives [NaN, NaN], which contains
> // nothing.
> //
> // This is the only file of the engine that calls a directed-rounding function or steps a float
> // outward: tools/check_layering.cmake refuses another.
> #pragma once
>
> #include <cmath>
> #include <limits>
>
> #ifdef __CUDACC__
> #define FG_IM __host__ __device__ inline
> #else
> #define FG_IM inline
> #endif
>
> namespace fg {
>
> // lo <= hi for a range that holds something. A range of one number has lo == hi.
> template <class R>
> struct Bounds {
>   R lo;
>   R hi;
> };
>
> // R is float or double.
> template <class R>
> struct IntervalMath {
>   using Real = R;
>   using B = Bounds<R>;
>
>   // Numbers, not functions of the standard library: a function that is not marked for the GPU is
>   // dropped from GPU code without a word when a template calls it, and its branch with it.
>   static constexpr R kInfinity = std::numeric_limits<R>::infinity();
>   static constexpr R kNoNumber = std::numeric_limits<R>::quiet_NaN();
>   static FG_IM constexpr R infinity() { return kInfinity; }
>   static FG_IM constexpr B entire() { return {-kInfinity, kInfinity}; }
>   static FG_IM constexpr B invalid() { return {kNoNumber, kNoNumber}; }
>   static FG_IM constexpr bool is_valid(const B& a) { return a.lo <= a.hi; }
>
>   // The next number toward minus infinity, and toward plus infinity.
>   // On the processor only: GPU code asks for the direction of each operation instead.
>   static inline R down(R x) { return std::nextafter(x, -kInfinity); }
>   static inline R up(R x) { return std::nextafter(x, kInfinity); }
>
>   static FG_IM B add(const B& a, const B& b) { return {add_down(a.lo, b.lo), add_up(a.hi, b.hi)}; }
>   static FG_IM B sub(const B& a, const B& b) { return {sub_down(a.lo, b.hi), sub_up(a.hi, b.lo)}; }
>   static FG_IM B mul(const B& a, const B& b) {
>     return {least(mul_down(a.lo, b.lo), mul_down(a.lo, b.hi), mul_down(a.hi, b.lo),
>                   mul_down(a.hi, b.hi)),
>             most(mul_up(a.lo, b.lo), mul_up(a.lo, b.hi), mul_up(a.hi, b.lo), mul_up(a.hi, b.hi))};
>   }
>   static FG_IM B div(const B& a, const B& b) {
>     if (!(b.lo > R(0) || b.hi < R(0))) {
>       return is_valid(a) && is_valid(b) ? entire() : invalid();
>     }
>     return {least(div_down(a.lo, b.lo), div_down(a.lo, b.hi), div_down(a.hi, b.lo),
>                   div_down(a.hi, b.hi)),
>             most(div_up(a.lo, b.lo), div_up(a.lo, b.hi), div_up(a.hi, b.lo), div_up(a.hi, b.hi))};
>   }
>   // The square root of the part of the range that is not negative. Invalid if there is none.
>   static FG_IM B sqrt(const B& a) {
>     if (!(a.hi >= R(0))) {
>       return invalid();
>     }
>     const R lo = a.lo <= R(0) ? R(0) : larger(R(0), sqrt_down(a.lo));
>     return {lo, a.hi == R(0) ? R(0) : sqrt_up(a.hi)};
>   }
>
>   // One operation on two numbers, rounded toward minus infinity (down) or plus infinity (up).
> #ifdef __CUDA_ARCH__
>   static FG_IM R add_down(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fadd_rd(x, y);
>     } else {
>       return __dadd_rd(x, y);
>     }
>   }
>   static FG_IM R add_up(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fadd_ru(x, y);
>     } else {
>       return __dadd_ru(x, y);
>     }
>   }
>   static FG_IM R sub_down(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fsub_rd(x, y);
>     } else {
>       return __dsub_rd(x, y);
>     }
>   }
>   static FG_IM R sub_up(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fsub_ru(x, y);
>     } else {
>       return __dsub_ru(x, y);
>     }
>   }
>   static FG_IM R mul_down(R x, R y) {
>     if (x == R(0) || y == R(0)) return R(0);
>     if constexpr (sizeof(R) == 4) {
>       return __fmul_rd(x, y);
>     } else {
>       return __dmul_rd(x, y);
>     }
>   }
>   static FG_IM R mul_up(R x, R y) {
>     if (x == R(0) || y == R(0)) return R(0);
>     if constexpr (sizeof(R) == 4) {
>       return __fmul_ru(x, y);
>     } else {
>       return __dmul_ru(x, y);
>     }
>   }
>   static FG_IM R div_down(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fdiv_rd(x, y);
>     } else {
>       return __ddiv_rd(x, y);
>     }
>   }
>   static FG_IM R div_up(R x, R y) {
>     if constexpr (sizeof(R) == 4) {
>       return __fdiv_ru(x, y);
>     } else {
>       return __ddiv_ru(x, y);
>     }
>   }
>   static FG_IM R sqrt_down(R x) {
>     if constexpr (sizeof(R) == 4) {
>       return __fsqrt_rd(x);
>     } else {
>       return __dsqrt_rd(x);
>     }
>   }
>   static FG_IM R sqrt_up(R x) {
>     if constexpr (sizeof(R) == 4) {
>       return __fsqrt_ru(x);
>     } else {
>       return __dsqrt_ru(x);
>     }
>   }
> #else
>   static FG_IM R add_down(R x, R y) { return down(x + y); }
>   static FG_IM R add_up(R x, R y) { return up(x + y); }
>   static FG_IM R sub_down(R x, R y) { return down(x - y); }
>   static FG_IM R sub_up(R x, R y) { return up(x - y); }
>   static FG_IM R mul_down(R x, R y) { return down(product(x, y)); }
>   static FG_IM R mul_up(R x, R y) { return up(product(x, y)); }
>   static FG_IM R div_down(R x, R y) { return down(x / y); }
>   static FG_IM R div_up(R x, R y) { return up(x / y); }
>   static FG_IM R sqrt_down(R x) { return down(std::sqrt(x)); }
>   static FG_IM R sqrt_up(R x) { return up(std::sqrt(x)); }
> #endif
>
>  private:
>   static FG_IM R product(R x, R y) { return (x == R(0) || y == R(0)) ? R(0) : x * y; }
>   static FG_IM R smaller(R x, R y) { return y < x ? y : x; }
>   static FG_IM R larger(R x, R y) { return x < y ? y : x; }
>   static FG_IM R least(R a, R b, R c, R d) { return smaller(smaller(a, b), smaller(c, d)); }
>   static FG_IM R most(R a, R b, R c, R d) { return larger(larger(a, b), larger(c, d)); }
> };
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Bounds]] - `contains` [EXTRACTED]
- [[IntervalMath]] - `contains` [EXTRACTED]
- [[add_down()]] - `contains` [EXTRACTED]
- [[add_up()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[div_down()]] - `contains` [EXTRACTED]
- [[div_up()]] - `contains` [EXTRACTED]
- [[face_set.cpp]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[interval_math_test.cpp]] - `imports` [EXTRACTED]
- [[interval_probe.h]] - `imports` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[mul_down()]] - `contains` [EXTRACTED]
- [[mul_up()]] - `contains` [EXTRACTED]
- [[patch_pieces.cpp]] - `imports` [EXTRACTED]
- [[sqrt_down()]] - `contains` [EXTRACTED]
- [[sqrt_up()]] - `contains` [EXTRACTED]
- [[sub_down()]] - `contains` [EXTRACTED]
- [[sub_up()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95