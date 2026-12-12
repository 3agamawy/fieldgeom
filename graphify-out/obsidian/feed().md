---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L221"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# feed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:221](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:221)

```cpp
void feed(Sha256& h, double x) {
  std::uint8_t bytes[8];
  std::memcpy(bytes, &x, 8);
  h.update(bytes);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Sha256]] - `references` [EXTRACTED]
- [[Sweptmake()]] - `calls` [EXTRACTED]
- [[feed()]] - `calls` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4