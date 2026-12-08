---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 141"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:56)

```cpp
// 53 random bits: the same sequence on every compiler, unlike the standard distributions.
inline double unit(std::mt19937_64& rng) {
  return static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
}
```
<!-- context:end -->

## Connections
- [[between()]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141