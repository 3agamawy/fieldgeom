---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# status_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:100)

```cpp
const fg::feature::Status& status_of(const std::vector<fg::feature::Status>& all, FeatureId id) {
  for (const fg::feature::Status& s : all) {
    if (s.feature == id) {
      return s;
    }
  }
  ADD_FAILURE() << "no status for feature " << id.v;
  return all.front();
}
```
<!-- context:end -->

## Connections
- [[Status_6]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds