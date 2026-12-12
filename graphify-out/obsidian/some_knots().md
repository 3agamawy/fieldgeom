---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# some_knots()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:84)

```cpp
// Knots that start and end `degree + 1` deep, or that run on past the range.
std::vector<double> some_knots(std::mt19937_64& rng, std::size_t count, std::uint32_t degree,
                               bool clamped) {
  std::vector<double> out(count + degree + 1);
  double at = draw(rng, -2.0, 2.0);
  for (std::size_t i = 0; i < out.size(); ++i) {
    const bool hold = clamped && (i <= degree || i > count);
    const bool twice = i > degree + 1 && i < count && degree > 1 && rng() % 4 == 0;
    if (i > 0 && !hold && !twice) {
      at += draw(rng, 0.3, 1.5);
    }
    out[i] = at;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[draw()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[sheet()]] - `calls` [EXTRACTED]
- [[size_t_48]] - `references` [EXTRACTED]
- [[uint32_t_75]] - `references` [EXTRACTED]
- [[vector_105]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354