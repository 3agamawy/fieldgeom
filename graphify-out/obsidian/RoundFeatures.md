---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 258"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# RoundFeatures

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundFeatures` · in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:95)

```cpp
struct RoundFeatures {
  std::vector<RoundFeature> list;  // by the lowest face number of each wall
  std::uint32_t recognized = 0;
  std::uint32_t ambiguous = 0;
  std::uint32_t unsupported = 0;
  std::uint64_t asked = 0;  // questions put to the solid's field
  friend bool operator==(const RoundFeatures&, const RoundFeatures&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-read()_3]] - `references` [EXTRACTED]
- [[Document]] - `references` [EXTRACTED]
- [[Documentrecognised()]] - `references` [EXTRACTED]
- [[Read]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[ambiguous_1]] - `defines` [EXTRACTED]
- [[asked_6]] - `defines` [EXTRACTED]
- [[list_2]] - `defines` [EXTRACTED]
- [[plan_edit()]] - `references` [EXTRACTED]
- [[recognise()]] - `references` [EXTRACTED]
- [[recognise.h]] - `contains` [EXTRACTED]
- [[recognized_1]] - `defines` [EXTRACTED]
- [[uint32_t_54]] - `references` [EXTRACTED]
- [[uint64_t_36]] - `references` [EXTRACTED]
- [[unsupported_1]] - `defines` [EXTRACTED]
- [[vector_86]] - `references` [EXTRACTED]
- [[write_json()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258