---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# IntervalMath

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:48)

```cpp
// R is float or double.
template <class R>
struct IntervalMath {
  using Real = R;
  using B = Bounds<R>;

  // Numbers, not functions of the standard library: a function that is not marked for the GPU is
  // dropped from GPU code without a word when a template calls it, and its branch with it.
  static constexpr R kInfinity = std::numeric_limits<R>::infinity();
  static constexpr R kNoNumber = std::numeric_limits<R>::quiet_NaN();
  static FG_IM constexpr R infinity() { return kInfinity; }
  static FG_IM constexpr B entire() { return {-kInfinity, kInfinity}; }
  static FG_IM constexpr B invalid() { return {kNoNumber, kNoNumber}; }
  static FG_IM constexpr bool is_valid(const B& a) { return a.lo <= a.hi; }

  // The next number toward minus infinity, and toward plus infinity.
  // On the processor only: GPU code asks for the direction of each operation instead.
  static inline R down(R x) { return std::nextafter(x, -kInfinity); }
  static inline R up(R x) { return std::nextafter(x, kInfinity); }

  static FG_IM B add(const B& a, const B& b) { return {add_down(a.lo, b.lo), add_up(a.hi, b.hi)}; }
  static FG_IM B sub(const B& a, const B& b) { return {sub_down(a.lo, b.hi), sub_up(a.hi, b.lo)}; }
  static FG_IM B mul(const B& a, const B& b) {
    return {least(mul_down(a.lo, b.lo), mul_down(a.lo, b.hi), mul_down(a.hi, b.lo),
                  mul_down(a.hi, b.hi)),
            most(mul_up(a.lo, b.lo), mul_up(a.lo, b.hi), mul_up(a.hi, b.lo), mul_up(a.hi, b.hi))};
  }
  static FG_IM B div(const B& a, const B& b) {
    if (!(b.lo > R(0) || b.hi < R(0))) {
      return is_valid(a) && is_valid(b) ? entire() : invalid();
    }
    return {least(div_down(a.lo, b.lo), div_down(a.lo, b.hi), div_down(a.hi, b.lo),
                  div_down(a.hi, b.hi)),
            most(div_up(a.lo, b.lo), div_up(a.lo, b.hi), div_up(a.hi, b.lo), div_up(a.hi, b.hi))};
  }
  // The square root of the part of the range that is not negative. Invalid if there is none.
  static FG_IM B sqrt(const B& a) {
    if (!(a.hi >= R(0))) {
      return invalid();
    }
    const R lo = a.lo <= R(0) ? R(0) : larger(R(0), sqrt_down(a.lo));
    return {lo, a.hi == R(0) ? R(0) : sqrt_up(a.hi)};
  }

  // One operation on two numbers, rounded toward minus infinity (down) or plus infinity (up).
#ifdef __CUDA_ARCH__
  static FG_IM R add_down(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fadd_rd(x, y);
    } else {
      return __dadd_rd(x, y);
    }
  }
  static FG_IM R add_up(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fadd_ru(x, y);
    } else {
      return __dadd_ru(x, y);
    }
  }
  static FG_IM R sub_down(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fsub_rd(x, y);
    } else {
      return __dsub_rd(x, y);
    }
  }
  static FG_IM R sub_up(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fsub_ru(x, y);
    } else {
      return __dsub_ru(x, y);
    }
  }
  static FG_IM R mul_down(R x, R y) {
    if (x == R(0) || y == R(0)) return R(0);
    if constexpr (sizeof(R) == 4) {
      return __fmul_rd(x, y);
    } else {
      return __dmul_rd(x, y);
```
*… 58 more lines: [include/fieldgeom/core/interval_math.h:46-183](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:46)*
<!-- context:end -->

## Connections
- [[3. Directed rounding behind a trait, and Linux CI]] - `references` [INFERRED]
- [[dot-add()_12]] - `method` [EXTRACTED]
- [[dot-div()]] - `method` [EXTRACTED]
- [[dot-down()]] - `method` [EXTRACTED]
- [[dot-entire()_1]] - `method` [EXTRACTED]
- [[dot-infinity()]] - `method` [EXTRACTED]
- [[dot-invalid()_1]] - `method` [EXTRACTED]
- [[dot-is_valid()_2]] - `method` [EXTRACTED]
- [[dot-larger()]] - `method` [EXTRACTED]
- [[dot-least()]] - `method` [EXTRACTED]
- [[dot-most()]] - `method` [EXTRACTED]
- [[dot-mul()]] - `method` [EXTRACTED]
- [[dot-product()_1]] - `method` [EXTRACTED]
- [[dot-smaller()]] - `method` [EXTRACTED]
- [[dot-sqrt()]] - `method` [EXTRACTED]
- [[dot-sub()]] - `method` [EXTRACTED]
- [[dot-up()]] - `method` [EXTRACTED]
- [[TEST()_49]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]
- [[kInfinity]] - `defines` [EXTRACTED]
- [[kNoNumber]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78