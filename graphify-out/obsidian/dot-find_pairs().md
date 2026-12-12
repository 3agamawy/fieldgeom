---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .find_pairs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:181](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:181)

```cpp
  // ------------------------------------------------------------------ which faces can meet
  // Two faces meet on the part only where both of their shapes matter. Splits space until a piece
  // has no new pair, or is small. `in` and `faces`: what matters in a piece that holds this one.
  void find_pairs(Vec3 c, Vec3 half, const f::Active& in, const std::vector<std::uint32_t>& faces) {
    const double reach = norm(half);
    f::Plain value{};
    const f::Active now = f::active_in(view_, f::point(view_, c.x, c.y, c.z),
                                       static_cast<float>(1.001 * reach), in, value);
    if (static_cast<double>(f::max_of(value.lo, -value.hi)) > reach) return;
    std::vector<std::uint32_t> here;
    for (const std::uint32_t i : faces) {
      const Surface& s = surfaces_[i];
      if (((now.run >> s.step) & 1U) != 0U && far_from(s, c) <= reach) here.push_back(i);
    }
    const std::size_t n = surfaces_.size();
    const bool small = reach < size_ / 12.0;
    bool more = false;
    for (std::size_t a = 0; a < here.size() && (small || !more); ++a) {
      for (std::size_t b = a + 1; b < here.size(); ++b) {
        char& pair = near_[here[a] * n + here[b]];
        more = more || pair == 0;
        if (small) pair = 1;
      }
    }
    if (small || !more) return;
    const bool x = half.x >= half.y && half.x >= half.z;
    const bool y = !x && half.y >= half.z;
    const Vec3 to{x ? 0.5 * half.x : 0.0, y ? 0.5 * half.y : 0.0, x || y ? 0.0 : 0.5 * half.z};
    for (const double side : {-1.0, 1.0}) find_pairs(c + side * to, half - to, now, here);
  }
```
<!-- context:end -->

## Connections
- [[dot-far_from()]] - `calls` [EXTRACTED]
- [[dot-find_pairs()]] - `calls` [EXTRACTED]
- [[dot-point()]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[uint32_t_62]] - `references` [EXTRACTED]
- [[vector_88]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28