---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# plus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:237](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:237)

```cpp
// " - 8", " + 8", or nothing for a 0.
std::string plus(double v) {
  const std::string n = number(std::fabs(v));
  return n == "0" ? std::string() : (v < 0.0 ? " - " : " + ") + n;
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[number()_4]] - `calls` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224