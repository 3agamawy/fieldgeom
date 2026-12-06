---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Diagnostics Counts"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# Features

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Features` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:102)

```cpp
// The features and datums of one shape, each list by increasing id.
struct Features {
  std::vector<Feature> list;
  std::vector<Datum> datums;
  std::uint64_t next_feature = 1;
  std::uint64_t next_datum = 1;

  const Feature* find(FeatureId id) const;
  const Datum* find_datum(DatumId id) const;
  bool empty() const { return list.empty() && datums.empty(); }
  friend bool operator==(const Features&, const Features&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-empty()]] - `method` [EXTRACTED]
- [[dot-find()_1]] - `method` [EXTRACTED]
- [[dot-find_datum()]] - `method` [EXTRACTED]
- [[Datum]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Featuresfind()]] - `method` [EXTRACTED]
- [[Featuresfind_datum()]] - `method` [EXTRACTED]
- [[datums]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[feature_text()]] - `references` [INFERRED]
- [[list_3]] - `defines` [EXTRACTED]
- [[name()_1]] - `references` [INFERRED]
- [[next_datum]] - `defines` [EXTRACTED]
- [[next_feature]] - `defines` [EXTRACTED]
- [[resolve()]] - `references` [INFERRED]
- [[uint64_t_15]] - `references` [EXTRACTED]
- [[validate()]] - `references` [INFERRED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts