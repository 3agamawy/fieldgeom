---
source_file: "apps/service/pack.h"
type: "code"
community: "Community 171"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[pack.h]] · [apps/service/pack.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/pack.h:27)

```cpp
// The nearest float32 that is not below the number: a bound stays a bound.
inline float up(double v) {
  const float f = static_cast<float>(v);
  return static_cast<double>(f) < v ? std::nextafter(f, std::numeric_limits<float>::infinity()) : f;
}
```
<!-- context:end -->

## Connections
- [[add_samples()]] - `calls` [INFERRED]
- [[pack.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171