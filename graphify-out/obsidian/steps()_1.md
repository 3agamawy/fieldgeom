---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 184"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# steps()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:147)

```cpp
std::int64_t steps(double v) { return std::llround(std::clamp(v / kFingerprintStep, -9e18, 9e18)); }
```
<!-- context:end -->

## Connections
- [[dot-leaf()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[int64_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184