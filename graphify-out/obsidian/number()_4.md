---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:230](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:230)

```cpp
// With as many digits as `per` has zeros.
std::string number(double v, double per = 1e9) {
  const double r = std::fabs(v) < 1e6 ? std::round(v * per) / per : v;
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, r == 0.0 ? 0.0 : r).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[place_text()]] - `calls` [EXTRACTED]
- [[plus()]] - `calls` [EXTRACTED]
- [[string_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224