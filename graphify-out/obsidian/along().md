---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 187"
location: "L244"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:244](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:244)

```cpp
// The distance along `d` from `from`: "x - 4", or "0.6*x + 0.8*z - 2". `even`: only its size
// counts.
std::string along(Vec3 d, Vec3 from, bool even) {
  constexpr double kTiny = 1e-12;
  const std::array<double, 3> c{d.x, d.y, d.z};
  if (even) {
    for (const double v : c) {
      if (std::fabs(v) <= kTiny) continue;
      if (v < 0.0) return along(-d, from, false);
      break;
    }
  }
  std::string out;
  for (std::size_t i = 0; i < 3; ++i) {
    if (std::fabs(c[i]) <= kTiny) continue;
    out += out.empty() ? (c[i] < 0.0 ? "-" : "") : (c[i] < 0.0 ? " - " : " + ");
    const std::string n = number(std::fabs(c[i]), 1e12);
    if (n != "1") out += n + "*";
    out += "xyz"[i];
  }
  return out + plus(-dot(d, from));
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[along()]] - `calls` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[from_axis()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[number()_3]] - `calls` [EXTRACTED]
- [[plus()]] - `calls` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187