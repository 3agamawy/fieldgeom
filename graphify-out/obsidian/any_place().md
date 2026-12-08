---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# any_place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:35)

```cpp
Frame3 any_place(std::mt19937_64& rng) {
  const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
  Frame3 f;
  double skew = 0.0;
  while (!make_frame({1000.0 * any(), 1000.0 * any(), 1000.0 * any()}, {any(), any(), any()},
                     {any(), any(), any()}, f, skew)) {
  }
  return f;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[make_frame()]] - `calls` [INFERRED]
- [[mt19937_64_5]] - `references` [EXTRACTED]
- [[shape()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186