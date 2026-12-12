---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L486"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# tolerance_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:486](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:486)

```cpp
double tolerance_of(const WitnessOptions& options, double size) {
  return options.tolerance > 0.0 && std::isfinite(options.tolerance) ? options.tolerance
                                                                     : size / 64.0;
}
```
<!-- context:end -->

## Connections
- [[WitnessOptions]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]
- [[witnesses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246