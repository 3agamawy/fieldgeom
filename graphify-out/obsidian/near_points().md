---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# near_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:93)

```cpp
// Points within 1 mm of the faces, on both sides.
std::vector<Vec3> near_points(const fg::brep::Bricks& bricks, const fg::Box3& box, std::size_t n,
                              unsigned threads) {
  std::vector<Vec3> out = make_points(box, n, false);
  std::vector<brick::Answer> at(n);
  evaluate(bricks, out, at, threads);
  std::mt19937_64 rng(0x5eed'0005);
  for (std::size_t i = 0; i < n; ++i) {
    const brick::Answer& a = at[i];
    if (a.state == brick::kCertified) {
      const double to = static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0 - a.value;
      out[i] = out[i] + to * Vec3{a.gx, a.gy, a.gz};
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[evaluate()_1]] - `calls` [INFERRED]
- [[make_points()]] - `calls` [EXTRACTED]
- [[run()_1]] - `calls` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162