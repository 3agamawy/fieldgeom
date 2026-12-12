---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L414"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# answers()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:414](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:414)

```cpp
std::vector<std::uint64_t> answers(const fg::api::Scene& scene) {
  std::vector<std::uint64_t> out;
  std::mt19937_64 rng(77);
  std::uniform_real_distribution<double> u(0.0, 1.0);
  for (int i = 0; i < 600; ++i) {
    const Vec3 p{-4.0 + 86.0 * u(rng), -4.0 + 54.0 * u(rng), -4.0 + 26.0 * u(rng)};
    const fg::eval::Sample s = fg::eval::evaluate(*scene.program, p).sample;
    std::uint64_t value = 0;
    std::uint64_t bound = 0;
    static_assert(sizeof(double) == sizeof(std::uint64_t));
    std::memcpy(&value, &s.value, sizeof value);
    std::memcpy(&bound, &s.error_bound, sizeof bound);
    out.push_back(value);
    out.push_back(bound);
    out.push_back(s.patch.bits);
    out.push_back(static_cast<std::uint64_t>(s.status));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Scene_13]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_17]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173